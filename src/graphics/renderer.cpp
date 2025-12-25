#include "renderer.h"

#include "renderer.h"
#include <cstdlib>

void Renderer::render(const HittableList& world, const std::string& filename) {
    const auto aspect_ratio = 16.0 / 9.0;
    const int image_width = 400;
    const int image_height = static_cast<int>(image_width / aspect_ratio);

    // If filename implies PNG, render to temp PPM first
    std::string output_file = filename;
    bool convert_to_png = false;
    if (filename.size() > 4 && filename.substr(filename.size() - 4) == ".png") {
        output_file = "temp_render.ppm";
        convert_to_png = true;
    }

    std::ofstream file(output_file);
    file << "P3\n" << image_width << ' ' << image_height << "\n255\n";

    Vector3 lower_left_corner(-2.0, -1.0, -1.0);
    Vector3 horizontal(4.0, 0.0, 0.0);
    Vector3 vertical(0.0, 2.0, 0.0);
    Vector3 origin(0.0, 0.0, 0.0);

    for (int j = image_height - 1; j >= 0; --j) {
        std::cerr << "\rScanlines remaining: " << j << ' ' << std::flush;
        for (int i = 0; i < image_width; ++i) {
            auto u = double(i) / (image_width - 1);
            auto v = double(j) / (image_height - 1);
            Ray r(origin, lower_left_corner + u*horizontal + v*vertical - origin);
            Vector3 pixel_color = ray_color(r, world);
            
            file << static_cast<int>(255.999 * pixel_color.x()) << ' '
                 << static_cast<int>(255.999 * pixel_color.y()) << ' '
                 << static_cast<int>(255.999 * pixel_color.z()) << '\n';
        }
    }
    std::cerr << "\nDone.\n";
    file.close();

    if (convert_to_png) {
        std::string command = "convert " + output_file + " " + filename;
        system(command.c_str());
        std::remove(output_file.c_str());
    }
}

void Renderer::open_window(const HittableList& world) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
        return;
    }

    const int width = config.windowWidth;
    const int height = config.windowHeight;

    SDL_Window* window = SDL_CreateWindow("Jingle Sleigh Ride (WASD + Mouse)", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_SHOWN);
    if (window == NULL) {
        std::cerr << "Window could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        return;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    
    // Capture mouse for first person look
    if (SDL_SetRelativeMouseMode(SDL_TRUE) < 0) {
        std::cerr << "Warning: Relative Mouse Mode not supported! " << SDL_GetError() << std::endl;
    }

    bool quit = false;
    SDL_Event e;
    
    // Main Game Loop (V3)
    while (!quit) {
        // 1. Input Handling
        while (SDL_PollEvent(&e) != 0) {
            if (e.type == SDL_QUIT) {
                quit = true;
            } else if (e.type == SDL_KEYDOWN) {
                if (e.key.keysym.sym == SDLK_ESCAPE) quit = true;
            } 
            // Removed SDL_MOUSEMOTION event handling here to use pumping below
        }
        
        // Mouse Input (Pump)
        int xrel, yrel;
        SDL_GetRelativeMouseState(&xrel, &yrel);
        camera.yaw += xrel * config.mouseSensitivity;
        camera.pitch -= yrel * config.mouseSensitivity;

        // Keyboard State
        const Uint8* currentKeyStates = SDL_GetKeyboardState(NULL);
        double speed = config.movementSpeed;
        double rotSpeed = 0.03;

        // Movement
        if (currentKeyStates[SDL_SCANCODE_W]) camera.position += camera.forward() * speed;
        if (currentKeyStates[SDL_SCANCODE_S]) camera.position += camera.forward() * -speed;
        if (currentKeyStates[SDL_SCANCODE_A]) camera.position += camera.right() * -speed;
        if (currentKeyStates[SDL_SCANCODE_D]) camera.position += camera.right() * speed;
        if (currentKeyStates[SDL_SCANCODE_SPACE]) camera.position += Vector3(0, speed, 0);
        if (currentKeyStates[SDL_SCANCODE_LSHIFT]) camera.position += Vector3(0, -speed, 0);
        
        // Manual Rotation Fallback (Arrow Keys)
        if (currentKeyStates[SDL_SCANCODE_LEFT]) camera.yaw -= rotSpeed;
        if (currentKeyStates[SDL_SCANCODE_RIGHT]) camera.yaw += rotSpeed;
        if (currentKeyStates[SDL_SCANCODE_UP]) camera.pitch += rotSpeed;
        if (currentKeyStates[SDL_SCANCODE_DOWN]) camera.pitch -= rotSpeed;

        // Debug Title
        std::string title = "Pos: " + std::to_string(camera.position.x()) + "," + 
                            std::to_string(camera.position.y()) + "," + 
                            std::to_string(camera.position.z()) + 
                            " | Yaw: " + std::to_string(camera.yaw);
        SDL_SetWindowTitle(window, title.c_str());

        // 2. Clear Screen (Configurable Sky)
        SDL_SetRenderDrawColor(renderer, 
            (int)(config.skyColor.x()*255), 
            (int)(config.skyColor.y()*255), 
            (int)(config.skyColor.z()*255), 
            255); 
        SDL_RenderClear(renderer);

        // 3. Render Scene (Rasterization)
        render_scene_rasterized(renderer, world, width, height);
        
        // 4. Swap Buffers
        SDL_RenderPresent(renderer);
        
        SDL_Delay(16); // ~60 FPS cap
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

// Simple Perspective Projection
Vector3 Renderer::project(Vector3 p, int width, int height) {
    // Translate relative to camera
    Vector3 relative = p - camera.position;
    
    // Rotate relative to camera orientation (Inverse Rotation Matrix)
    // Simplified for Yaw/Pitch
    double cp = cos(camera.pitch);
    double sp = sin(camera.pitch);
    double cy = cos(camera.yaw);
    double sy = sin(camera.yaw);
    
    // Rotate Y (Yaw) then X (Pitch)
    double x = relative.x() * cy - relative.z() * sy;
    double z = relative.x() * sy + relative.z() * cy;
    double y = relative.y();
    
    double y2 = y * cp - z * sp;
    double z2 = y * sp + z * cp;
    
    // Camera looks down -Z axis.
    // So "depth" in front of camera is -z2.
    double depth = -z2;

    // If behind camera (depth <= small epsilon), return indicator
    if (depth <= 0.1) return Vector3(0, 0, -1);
    
    // Perspective Divide
    double fov = config.fov; // zoom factor
    // x is Right, y is Up.
    double px = (x / depth) * fov + width / 2.0;
    double py = height / 2.0 - (y2 / depth) * fov; // Invert Y for screen coords
    
    return Vector3(px, py, depth);
}

void Renderer::draw_line_3d(SDL_Renderer* renderer, Vector3 p1, Vector3 p2, int width, int height) {
    Vector3 s1 = project(p1, width, height);
    Vector3 s2 = project(p2, width, height);
    
    // Clipping based on returned depth (stored in z component of s1/s2)
    // We stored 'depth' in z, which is positive for visible points
    if (s1.z() > 0 && s2.z() > 0) {
        SDL_RenderDrawLine(renderer, (int)s1.x(), (int)s1.y(), (int)s2.x(), (int)s2.y());
    }
}

void Renderer::render_scene_rasterized(SDL_Renderer* renderer, const HittableList& world, int width, int height) {
    for (const auto& object : world.objects) {
        // Get Color
        Vector3 c = object->getColor();
        SDL_SetRenderDrawColor(renderer, (int)(c.x()*255), (int)(c.y()*255), (int)(c.z()*255), 255);

        // Rasterize Primitives
        // Sphere (Approximate with 3 circles)
        auto sphere = std::dynamic_pointer_cast<Sphere>(object);
        if (sphere) {
             // Draw 3 orthogonal circles
             for(int i=0; i<360; i+=20) {
                 double rad = i * 3.14159 / 180.0;
                 double rad2 = (i+20) * 3.14159 / 180.0;
                 // Circle XY
                 draw_line_3d(renderer, 
                    sphere->center + Vector3(cos(rad)*sphere->radius, sin(rad)*sphere->radius, 0),
                    sphere->center + Vector3(cos(rad2)*sphere->radius, sin(rad2)*sphere->radius, 0), width, height);
                 // Circle XZ
                 draw_line_3d(renderer, 
                    sphere->center + Vector3(cos(rad)*sphere->radius, 0, sin(rad)*sphere->radius),
                    sphere->center + Vector3(cos(rad2)*sphere->radius, 0, sin(rad2)*sphere->radius), width, height);
             }
        }
        
        // Cube (Wireframe box)
        auto cube = std::dynamic_pointer_cast<Cube>(object);
        if (cube) {
            Vector3 v[8];
            Vector3 min = cube->min;
            Vector3 max = cube->max;
            v[0] = Vector3(min.x(), min.y(), min.z());
            v[1] = Vector3(max.x(), min.y(), min.z());
            v[2] = Vector3(max.x(), max.y(), min.z());
            v[3] = Vector3(min.x(), max.y(), min.z());
            v[4] = Vector3(min.x(), min.y(), max.z());
            v[5] = Vector3(max.x(), min.y(), max.z());
            v[6] = Vector3(max.x(), max.y(), max.z());
            v[7] = Vector3(min.x(), max.y(), max.z());
            
            // Edges
            draw_line_3d(renderer, v[0], v[1], width, height); draw_line_3d(renderer, v[1], v[2], width, height);
            draw_line_3d(renderer, v[2], v[3], width, height); draw_line_3d(renderer, v[3], v[0], width, height);
            
            draw_line_3d(renderer, v[4], v[5], width, height); draw_line_3d(renderer, v[5], v[6], width, height);
            draw_line_3d(renderer, v[6], v[7], width, height); draw_line_3d(renderer, v[7], v[4], width, height);
            
            draw_line_3d(renderer, v[0], v[4], width, height); draw_line_3d(renderer, v[1], v[5], width, height);
            draw_line_3d(renderer, v[2], v[6], width, height); draw_line_3d(renderer, v[3], v[7], width, height);
        }
        
        // Mesh (Wireframe Triangles)
        auto mesh = std::dynamic_pointer_cast<Mesh>(object);
        if (mesh) {
            for (size_t i = 0; i < mesh->indices.size(); i += 3) {
                Vector3 v0 = mesh->vertices[mesh->indices[i]];
                Vector3 v1 = mesh->vertices[mesh->indices[i+1]];
                Vector3 v2 = mesh->vertices[mesh->indices[i+2]];
                
                draw_line_3d(renderer, v0, v1, width, height);
                draw_line_3d(renderer, v1, v2, width, height);
                draw_line_3d(renderer, v2, v0, width, height);
            }
        }
    }
}

Vector3 Renderer::ray_color(const Ray& r, const HittableList& world) {
    HitRecord rec;
    if (world.hit(r, 0, std::numeric_limits<double>::infinity(), rec)) {
        // We stashed color in rec.normal in the Sphere::hit method for this simple version
        return rec.normal; 
    }
    Vector3 unit_direction = unit_vector(r.direction());
    auto t = 0.5*(unit_direction.y() + 1.0);
    // Dark Night Sky: Black to Deep Blue
    return (1.0-t)*Vector3(0.0, 0.0, 0.0) + t*Vector3(0.0, 0.0, 0.2);
}

void Renderer::export_obj(const HittableList& scene, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Could not open file " << filename << " for export." << std::endl;
        return;
    }

    file << "# Jingle Sleigh Export\n";
    file << "o JingleScene\n";

    int vertexOffset = 1;

    for (const auto& obj : scene.objects) {
        // Try to cast to Mesh
        auto mesh = std::dynamic_pointer_cast<Mesh>(obj);
        if (mesh) {
            file << "g Mesh_" << vertexOffset << "\n";
            for (const auto& v : mesh->vertices) {
                file << "v " << v.x() << " " << v.y() << " " << v.z() << "\n";
            }
            for (size_t i = 0; i < mesh->indices.size(); i += 3) {
                 file << "f " << (mesh->indices[i] + vertexOffset) << " " 
                              << (mesh->indices[i+1] + vertexOffset) << " " 
                              << (mesh->indices[i+2] + vertexOffset) << "\n";
            }
            vertexOffset += mesh->vertices.size();
        }
        
        // Let's add simple Cube export
        auto cube = std::dynamic_pointer_cast<Cube>(obj);
        if (cube) {
            double s = cube->size / 2.0;
            Vector3 c = cube->center;
            // 8 vertices
            Vector3 v[8] = {
                c + Vector3(-s, -s, -s), c + Vector3(s, -s, -s), c + Vector3(s, s, -s), c + Vector3(-s, s, -s),
                c + Vector3(-s, -s, s), c + Vector3(s, -s, s), c + Vector3(s, s, s), c + Vector3(-s, s, s)
            };
            for(int k=0; k<8; k++) file << "v " << v[k].x() << " " << v[k].y() << " " << v[k].z() << "\n";
            
            // 6 faces (2 triangles each) - naive indices mapping
            int indices[] = {
                0,1,2, 0,2,3, // back
                4,5,6, 4,6,7, // front
                0,1,5, 0,5,4, // bottom
                2,3,7, 2,7,6, // top
                0,3,7, 0,7,4, // left
                1,2,6, 1,6,5  // right
            };
            
            for(int k=0; k<36; k+=3) {
                 file << "f " << (indices[k] + vertexOffset) << " " 
                              << (indices[k+1] + vertexOffset) << " " 
                              << (indices[k+2] + vertexOffset) << "\n";
            }
            vertexOffset += 8;
        }
    }
    
    file.close();
}
