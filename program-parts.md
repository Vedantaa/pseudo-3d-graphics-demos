# Project structure

The demo follows the signal flow of a modular synthesizer. A source
supplies a value, an operation transforms it, and composition decides
which effects it drives. See [the README](README.md#where-to-make-changes)
for the current file layout and tuning workflow.

For example, [UpdateFrame](src/frame.c) measures how far the player actually
moved. [Composition](src/composition/composition.c) sends that distance to
both ground and sky. Their operations apply separate response coefficients
from [tuning](src/tuning/), so either effect can change independently.
