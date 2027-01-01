#include <iostream>
#include <string>

#include "scenes.h"

struct scene {
    std::string name;
    void (*render)();
};

const scene scenes[] = {
    {"cornell", cornell_box}, {"spheres", three_spheres}, {"random", random_spheres},
    {"caustics", caustics},   {"mirrors", mirrors},       {"neon", neon},
    {"bubbles", bubbles},     {"sunset", sunset},         {"gallery", gallery},
};

int main(int argc, char *argv[]) {
    std::string name = argc > 1 ? argv[1] : "cornell";

    for (const auto &s : scenes) {
        if (s.name == name) {
            s.render();
            return 0;
        }
    }

    std::cerr << "Unknown scene: " << name << "\nUsage: caustic [scene] > image.ppm\nScenes:";
    for (const auto &s : scenes)
        std::cerr << ' ' << s.name;
    std::cerr << '\n';
    return 1;
}
