# opengl-raytracing

A GPU path tracer written in an OpenGL fragment shader, with a free-fly camera.

![preview](images/preview.png)

## Features

- Diffuse, metal and glass materials
- Depth of field
- Procedural sphere scene (golden-angle spiral)
- Camera controls: `WASD` to move, `Q`/`E` for down/up, mouse to look

## Build

Open `opengl-raytracing.slnx` in Visual Studio 2026 and run (x64). The dependencies are already included.

## Next steps

Performance: it currently runs at about 8 FPS. The plan is to add progressive rendering (accumulating samples across frames) and a BVH.

## References

- [Ray Tracing in One Weekend](https://raytracing.github.io/)
- [LearnOpenGL](https://learnopengl.com/)
