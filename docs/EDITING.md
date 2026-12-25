# Edit the profile

The GitHub profile page is rendered from the repository's root README. Edit README.md for section order, wording, links, and image size.

## Visual assets

- assets/companion.svg — ASCII face, eye color, blink timing, orbit, and labels. This file is used directly by the README and is safe to edit.
- assets/model-demo.svg — network nodes, connections, labels, and demo status. Keep its status clear that no live model metrics are connected.
- assets/generated/header.svg — profile banner image. It is an output from the C++ design generator.
- GitHub contribution graph — loaded from the public graph service URL in README.md. Change its hex color or username in that URL.

Commit and push changes to main to update the profile page. GitHub profile READMEs display SVG images, but do not run page JavaScript or CSS; cursor-tracking behavior cannot be added to the README itself.
