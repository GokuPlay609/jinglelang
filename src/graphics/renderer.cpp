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

    const auto aspect_ratio = 16.0 / 9.0;
    const int image_width = 800; // Bigger window
    const int image_height = static_cast<int>(image_width / aspect_ratio);

    SDL_Window* window = SDL_CreateWindow("Jingle Workshop 3D View", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, image_width, image_height, SDL_WINDOW_SHOWN);
    if (window == NULL) {
        std::cerr << "Window could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        return;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    
    // Clear screen to black first
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    SDL_RenderPresent(renderer);

    Vector3 lower_left_corner(-2.0, -1.0, -1.0);
    Vector3 horizontal(4.0, 0.0, 0.0);
    Vector3 vertical(0.0, 2.0, 0.0);
    Vector3 origin(0.0, 0.0, 0.0);

    // Initial Render
    SDL_Event e;
    for (int j = image_height - 1; j >= 0; --j) {
         // Keep window responsive during render
         while (SDL_PollEvent(&e)) { if (e.type == SDL_QUIT) return; }
         
         for (int i = 0; i < image_width; ++i) {
            auto u = double(i) / (image_width - 1);
            auto v = double(j) / (image_height - 1);
            Ray r(origin, lower_left_corner + u*horizontal + v*vertical - origin);
            Vector3 pixel_color = ray_color(r, world);
            
            SDL_SetRenderDrawColor(renderer, 
                static_cast<int>(255.999 * pixel_color.x()),
                static_cast<int>(255.999 * pixel_color.y()),
                static_cast<int>(255.999 * pixel_color.z()), 
                255);
            SDL_RenderDrawPoint(renderer, i, image_height - 1 - j);
        }
        // Update screen every scanline or so to see progress
        if (j % 10 == 0) SDL_RenderPresent(renderer);
    }
    SDL_RenderPresent(renderer);

    bool quit = false;
    while (!quit) {
        while (SDL_PollEvent(&e) != 0) {
            if (e.type == SDL_QUIT) {
                quit = true;
            }
        }
        SDL_Delay(100);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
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
