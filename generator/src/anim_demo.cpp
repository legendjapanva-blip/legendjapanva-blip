// Dev tool: writes the three animation SVGs with default theme. Phase 6 wires this to profile.yml.
#include <fstream>
#include <iostream>
#include "animations.hpp"
using namespace igris::anim;
static void put(const std::string& p, const std::string& c) { std::ofstream(p, std::ios::binary) << c; std::cout << p << " " << c.size() << " bytes\n"; }
int main(int argc, char** argv) {
  std::string out = argc > 1 ? argv[1] : ".";
  Theme t; Options o;
  if (argc > 2) o.intensity = argv[2];
  put(out + "/orbits.svg", orbits_svg(t, o));
  put(out + "/status.svg", status_svg(t, o, "IGRIS", "In development"));
  put(out + "/swarm.svg", swarm_svg(t, o));
}
