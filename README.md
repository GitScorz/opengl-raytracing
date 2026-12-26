# opengl-raytracing

A small path tracer that lives in a fragment shader. I'm making it to learn how this stuff works.

![preview](images/preview.png)

Diffuse, metal and glass spheres, a bit of depth of field, and a camera you can fly around with `WASD`, `Q`/`E` and the mouse.

The spiral scene is AI generated, I just wanted something nice to look at. Set `USE_PHYLLOTAXIS` to `false` in `main.cpp` for the plain one from the book.

## The BVH

Every ray used to test every sphere. Now the spheres sit in boxes inside boxes, and a ray that misses a box skips everything in it. The tree is built in C++, flattened into an array, and walked in the shader with a small stack.

The spiral went from 11 to 16 FPS at 800x600. With only five spheres it got slower, oh well.

## Running it

Open `opengl-raytracing.slnx` in Visual Studio 2026 and run it (x64). Dependencies are included.

## Next

Progressive rendering, and a smarter BVH.

## Thanks to

- [Ray Tracing in One Weekend](https://raytracing.github.io/)
- [LearnOpenGL](https://learnopengl.com/)
