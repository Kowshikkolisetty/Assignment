# C++ Circle Assignment

## Development

Built with Visual Studio and the included Win32 GLUT/OpenGL files. Open
`Assignment.sln`, build `Assignment.vcxproj`, and run the generated executable.

## Controls

- `1`: Circle rasterization mode
- `2`: Best-fit circle mode
- Left mouse drag: Draw a circle in mode 1
- Left mouse click: Toggle a grid point in mode 2
- `G`: Fit a least-squares circle to selected points in mode 2
- `C`: Clear/reset the grid
- `Esc`: Exit

## Algorithms

The application displays a 20 by 20 grid with 400 points. In circle rasterization
mode, the mouse-down position is the exact center and mouse motion updates the
radius. Seventy-two angular sectors are used to find grid points near the
circumference. The selected distances are used to calculate inner and outer
circle radii.

In circle-fitting mode, selected coordinates are passed to an algebraic
least-squares fitter. The implementation constructs the normal equations for

`x^2 + y^2 + Ax + By + C = 0`

and solves them with three-variable Gaussian elimination and partial pivoting.
Coordinates are normalized before solving to improve numerical stability.
