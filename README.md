# Conway's Game of Life

Conway's Game of Life animation implemented in C, using Raylib for graphics.


https://github.com/user-attachments/assets/68142e44-92d2-4631-bcc1-5e1b90f901b2


# Compile and Run

`$ make && make run`

To compile Raylib: `$ cd raylib-5.5/src && make`

# Controls

- Press `P` to pause/unpause the animation.
- Press `Space` to hide/unhide the grid.
- While the game is paused, use your left mouse button to activate/deactivate any cell.

# Design Decisions

- The neighbors of any cell that lies on the very edge wrap around to the opposite side of the screen.

# TODO

- [ ] Decouple the logic of drawing the cells to support any shape.
- [X] Implement pausing and resuming the animation.
- [X] Allow the user to select cells toggling them alive/dead.
- [ ] Implement saving the animation as a video file.
  - Could probably save each frame and send them to `ffmpeg` for this, but Raylib might be able to do this.
- [ ] Implement a zoom in/out feature.
- [X] Implement disabling/enabling the grid.
- [X] Refactor `draw_grid`.
- [X] When paused, highlight the current cell the mouse is over.

# References

- [Conway's Game of Life Wikipedia Article](https://en.wikipedia.org/wiki/Conway's_Game_of_Life)
- [Raylib](https://www.raylib.com/)
