Making raycasted visual demos

Now with digital differential analyzer raycasting

## ASCII levels
Levels are ascii, make more with the python script included in project base.


## Build and test

Install GCC, Make, raylib with its development files, and Rust 1.85+ with Cargo.
Run `make run` from the repository root or `make test` for the C test suite.
Use `make operations` to build just the Rust static library.

C owns the map, input, and raylib rendering. Each directory in
`src/operations` pairs a C header with its Rust implementation in `mod.rs`.
Keep the shared layouts in `lib.rs` synchronized with raylib and
`src/sources/map/map.h`, including map dimensions, sprite capacity, and tile size.
