# Conway's Game of Life

Conway's Game of Life animation implemented in C, using Raylib for graphics.


https://github.com/user-attachments/assets/68142e44-92d2-4631-bcc1-5e1b90f901b2


# Compile and Run

`$ make && make run`

To compile Raylib: `$ cd raylib-5.5/src && make`

# TODO

- [ ] Decouple the logic of drawing the cells to support any shape.
- [X] Implement pausing and resuming the animation.
- [ ] Allow the user to select cells toggling them alive/dead.
- [ ] Implement saving the animation as a video file.
  - Could probably save each frame and send them to `ffmpeg` for this, but Raylib might be able to do this.
- [ ] Implement a zoom in/out feature.
- [X] Implement disabling/enabling the grid.
- [ ] Refactor `draw_grid`.
- [ ] When paused, highlight the current cell the mouse is over.

# References

- [Conway's Game of Life Wikipedia Article](https://en.wikipedia.org/wiki/Conway's_Game_of_Life)
- [Raylib](https://www.raylib.com/)
