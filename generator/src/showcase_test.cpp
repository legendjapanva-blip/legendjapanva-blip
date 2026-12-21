#include <cassert>
#include <fstream>
#include <iostream>
#include "showcase.hpp"
using namespace igris::showcase;
int main(int argc, char** argv) {
  std::string out = argc > 1 ? argv[1] : ".";
  igris::anim::Theme t; igris::anim::Options o;
  // 1. completely empty project -> section hidden
  Project e; bool tr = true;
  assert(project_markdown(e, "x.svg", &tr).empty() && !tr);
  // 2. what the shipped config would produce today (no implemented/roadmap/stack/stage/repo)
  Project cur; cur.name = "IGRIS"; cur.description = "Voice-driven desktop assistant with a native HUD."; cur.status = "In development";
  std::string a = project_markdown(cur, "x.svg", &tr);
  assert(a.find("Implemented") == std::string::npos && a.find("Roadmap") == std::string::npos);
  assert(a.find("Stack") == std::string::npos && a.find("Repository") == std::string::npos && !tr);
  std::ofstream(out + "/showcase_current.md") << a;
  // 3. full TEST data (placeholders, not real IGRIS facts) -> all blocks, escaping, blank filtering
  Project full; full.name = "Demo|Project"; full.description = "A <b>demo</b> line.\nSecond line."; full.status = "Alpha";
  full.stage = "alpha"; full.repository_url = "https://example.com/demo"; full.stack = {"C++", "", "a`b"};
  full.implemented = {"Feature A", "  "}; full.roadmap = {"Feature B"};
  std::string b = project_markdown(full, "assets/generated/stage.svg", &tr);
  assert(tr && b.find("<b>") == std::string::npos && b.find("Demo\\|Project") != std::string::npos);
  assert(b.find("- \n") == std::string::npos && b.find("planned, not yet implemented") != std::string::npos);
  std::ofstream(out + "/showcase_full_test.md") << b;
  // 4. unknown stage text -> no tracker (never guessed)
  Project u = cur; u.stage = "in development"; project_markdown(u, "x", &tr); assert(!tr);
  std::ofstream(out + "/stage_alpha.svg") << stage_svg(t, o, "alpha");
  std::ofstream(out + "/stage_unset.svg") << stage_svg(t, o, "");
  std::cout << "all showcase tests passed\n";
}
