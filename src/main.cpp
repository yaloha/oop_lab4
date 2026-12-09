#include <iostream>

#include "cone.h"
#include "cube.h"
#include "solid_set.h"
#include "sphere.h"

int main() {
    SolidSet figures;
    figures.add(new Sphere(2.0));
    figures.add(new Cube(3.0));
    figures.add(new Cone(3.0, 4.0));

    std::cout << figures;
    std::cout << "size: " << figures.size() << '\n';

    for (size_t i = 0; i < figures.size(); ++i) {
        const Solid& solid = figures[i];
        std::cout << "metric = " << static_cast<double>(solid) << '\n';

        if (const auto* cone = dynamic_cast<const Cone*>(&solid))
            std::cout << "slant height = " << cone->slant_height() << '\n';
    }

    std::cout << "total volume = " << figures.total_volume() << '\n';
    return 0;
}
