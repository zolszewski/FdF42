# FdF

<table>
<tr>
<td valign="top" width="60%">

A small 3D wireframe viewer for elevation maps, built with C and MiniLibX.

## Build and run

On Linux, install the X11 development libraries required by MiniLibX, then build and launch with a `.fdf` map:

```sh
make
./fdf maps/42.fdf
```

Run `make re` to rebuild from scratch; `make clean` removes build objects and MiniLibX.

</td>
<td width="40%" align="right">

<img src="fdf_demo.gif" alt="FdF demo" width="400">

</td>
</tr>
</table>

## Controls

- **W / A / S / D** — move the view
- **Space / Left Shift** — move up / down
- **Arrow keys** — rotate
- **I / P** — isometric / perspective projection
- **Esc** — quit
