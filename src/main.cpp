#include <charconv>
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
    {"pyramid", pyramid},
};

void print_usage(std::ostream &out) {
    out << "Usage: caustic [scene] [options] > image.ppm\n\n"
        << "Options (each scene has its own defaults):\n"
        << "  --width N     Image width in pixels\n"
        << "  --samples N   Rays per pixel: more means less grain, but slower\n"
        << "  --depth N     Maximum number of bounces per ray\n"
        << "  --help        Show this message\n\n"
        << "Scenes:";
    for (const auto &s : scenes)
        out << ' ' << s.name;
    out << '\n';
}

int fail(const std::string &message) {
    std::cerr << message << "\n\n";
    print_usage(std::cerr);
    return 1;
}

// Reads a whole number of at least 1. Returns false for anything else.
bool parse_positive(const std::string &text, int &value) {
    auto end = text.data() + text.size();
    auto result = std::from_chars(text.data(), end, value);
    return result.ec == std::errc() && result.ptr == end && value > 0;
}

int main(int argc, char *argv[]) {
    std::string name;

    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];

        if (arg == "--help") {
            print_usage(std::cout);
            return 0;
        }

        int *option = nullptr;
        if (arg == "--width")
            option = &options.width;
        else if (arg == "--samples")
            option = &options.samples;
        else if (arg == "--depth")
            option = &options.depth;

        if (option) {
            if (i + 1 == argc || !parse_positive(argv[i + 1], *option))
                return fail(arg + " needs a whole number above 0");
            i++; // the number is already read
        } else if (arg[0] == '-') {
            return fail("Unknown option: " + arg);
        } else if (name.empty()) {
            name = arg;
        } else {
            return fail("Only one scene at a time: " + name + " or " + arg);
        }
    }

    if (name.empty())
        name = "cornell";

    for (const auto &s : scenes) {
        if (s.name == name) {
            s.render();
            return 0;
        }
    }

    return fail("Unknown scene: " + name);
}
