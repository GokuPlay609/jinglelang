#pragma once
#include "scene.h"
#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <SDL2/SDL.h>

struct Camera {
    Vector3 position;
    double yaw;   // Rotation around Y axis (in radians)
    double pitch; // Rotation around X axis (in radians)
    
    Camera() : position(0, 0, 2), yaw(0), pitch(0) {} // Start slightly back
    
    Vector3 forward() const {
        return Vector3(sin(yaw) * cos(pitch), sin(pitch), -cos(yaw) * cos(pitch));
    }
    
    Vector3 right() const {
        return Vector3(cos(yaw), 0, sin(yaw));
    }
};

struct RendererConfig {
    int windowWidth = 800;
    int windowHeight = 600;
    double movementSpeed = 0.1;
    double mouseSensitivity = 0.01;
    double fov = 400.0;
    Vector3 skyColor = Vector3(0, 5.0/255.0, 25.0/255.0); // Night Blue
    bool wireframe = false; // Placeholder for mode
};

class Renderer {
public:
    void render(const HittableList& world, const std::string& filename);
    void open_window(const HittableList& world);
    void export_obj(const HittableList& world, const std::string& filename);
    
    // V3: Camera for interactive mode
    Camera camera;
    
    // V4: Configuration
    RendererConfig config;

private:
    Vector3 ray_color(const Ray& r, const HittableList& world);
    
    // V3: Rasterization Helpers
    void render_scene_rasterized(SDL_Renderer* renderer, const HittableList& world, int width, int height);
    void draw_line_3d(SDL_Renderer* renderer, Vector3 p1, Vector3 p2, int width, int height);
    Vector3 project(Vector3 p, int width, int height);
};
