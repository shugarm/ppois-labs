#include <iostream>

#include "audio/collection_system.hpp"
#include "cli/console.hpp"

int main() {
    audio::CollectionSystem system;
    cli::Console console(std::cin, std::cout, system);
    console.run();
    return 0;
}
