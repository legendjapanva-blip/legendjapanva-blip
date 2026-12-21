// Dev tool: writes the IGRIS core SVG with the default theme. Phase 6 wires this to profile.yml.
#include <fstream>
#include <iostream>
#include "animations.hpp"
using namespace igris::anim;
int main(int argc, char** argv) {
  std::string out = argc > 1 ? argv[1] : ".";
  Theme t; Options o;
  if (argc > 2) o.intensity = argv[2];
  std::string c = orbits_svg(t, o);
  std::ofstream(out + "/orbits.svg", std::ios::binary) << c;
  std::cout << out << "/orbits.svg " << c.size() << " bytes\n";
}
