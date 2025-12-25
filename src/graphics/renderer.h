#pragma once
#include "scene.h"
#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <SDL2/SDL.h>

class Renderer {
public:
    void render(const HittableList& world, const std::string& filename);
    void open_window(const HittableList& world);

private:
    Vector3 ray_color(const Ray& r, const HittableList& world);
};
