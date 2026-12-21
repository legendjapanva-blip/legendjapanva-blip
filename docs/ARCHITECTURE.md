# Architecture (Phase 1)

Separate from the IGRIS codebase. This project only reads public info about it.

## Layout
- profile/profile.yml        single source of truth (Phase 2)
- generator/                 C++17 generator, no dependencies (Phase 6)
- animations/                SVG source templates (Phase 3)
- templates/sections/        one Markdown module per README section
- assets/source/             untouched originals (banner, pfp, HUD reference)
- assets/pfp.jpg, banner.jpg processed copies used by the README
- assets/generated/          generated SVG/GIF output (never hand-edited)
- docs/                      ARCHITECTURE, later SETUP and CUSTOMIZATION

## README sections, in order
header, identity, project, status, skills, learning, education, role,
internship, achievements, stats, activity, repos, social, footer

## Rules
1. Each section is its own template file; the generator concatenates them.
2. A section is omitted if `visible: false` OR all its fields are empty
   (no empty headings, no broken images).
3. Placeholders use {{dotted.key}} and map to profile.yml keys.
4. Nothing is invented: unknown values stay empty until provided.
5. Showcased project is a config block, so IGRIS can be swapped later.
6. Planned features go under roadmap, never under implemented.

## Defaults assumed (change in Phase 2 config)
- display name: SYLVARQ.IGRIS (as last typed)
- github username: legendjapanva-blip
- palette: black base, blue-white core, violet frame, crimson accents
- banner used as-is inside a dark frame
