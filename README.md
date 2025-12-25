# Jingle Language 🎄

**Jingle** is the most festive programming language ever created. It runs on the "Santa Core" interpreter and features the "Workshop" 3D engine.

## The Festive Syntax

Forget boring keywords. In Jingle, you code with Christmas spirit:

| Feature | Old Boring Name | **Jingle Name** |
| :--- | :--- | :--- |
| Variable | `var` / `gift` | `present` |
| Print | `print` / `sayho` | `ho_ho_ho` |
| If | `if` | `check_list` (As in "check it twice") |
| Else | `else` | `nice` |
| While | `while` | `sleigh_loop` |

### The Workshop (3D Commands)

- `build_snowman(x, y, z)`: Build a snowmanfriend.
- `decorate_tree(x, y, z)`: Place a festive tree.
- `wrap_gift(x, y, z, size)`: Create a 3D gift box.
- `capture_magic("filename.png")`: Save your creation as an image.
- `open_sleigh_window()`: View your creation live.

### The Toy Maker (V2 - Custom Shapes)
- `start_toy()`: Begin a new shape.
- `add_star(x, y, z)`: Add a vertex.
- `connect_stars(i1, i2, i3)`: Create a face between 3 stars.
- `finish_toy()`: Add shape to scene.
- `export_sleigh("model.obj")`: Export scene to 3D model file.

- `export_sleigh("model.obj")`: Export scene to 3D model file.

### The Control Room (V4 - Engine Configuration)
- `set_sleigh_speed(speed)`: Set WASD movement speed (default: 0.1).
- `set_reindeer_sensitivity(sens)`: Set Mouse sensitivity (default: 0.01).
- `set_sleigh_window_size(w, h)`: Set window resolution.
- `set_sky_color(r, g, b)`: Set background color (0.0-1.0).
- `set_fov(fov)`: Set field of view zoom factor.
- `teleport_sleigh(x, y, z)`: Teleport camera.

## Controls (Sleigh Ride Mode)
When you run `open_sleigh_window()`, the interactive engine starts:
- **Mouse**: Look around.
- **W/A/S/D**: Move.
- **Space/Shift**: Up/Down.
- **ESC**: Exit.

## Installation

```bash
./install_jingle.sh
```

## Example Script

```jingle
ho_ho_ho "Merry Christmas!";

present joy = 100;
check_list (joy > 50) {
    ho_ho_ho "You have been very good!";
} nice {
    ho_ho_ho "Coal for you.";
}

build_snowman(0, 0, -5);
decorate_tree(2, 0, -5);
wrap_gift(-2, 0, -5, 1.0);

capture_magic("holiday_card.png");
open_sleigh_window();
```

Happy Coding! 🎅
