# Bunny Garden (Minesweeper Course Project)

A console-based C++ Minesweeper game built with dynamic 2D memory allocation, safe first-move protection, and a file-based Test Mode for grading.

## Team Members
* **Partner 1:** [Mah Noor Mehmood] — [BSCS26011 / Mahnoor22-m]
* **Partner 2:** [Ramshah Asif] — [BSCS26017 / ramshah16]

## Features Implemented
* **Custom Grid & Validation:** Supports dynamic 2D boards from `2x2` up to `30x30` with `1` to `(rows * cols) - 1` hidden holes.
* **Game Modes:**
  * **Mode 1 (Normal Mode):** Randomly places hidden holes across the board.
  * **Mode 2 (Test Mode):** Loads exact grid dimensions and hole positions from `test_board.txt`.
* **Safe First Hop:** Guarantees the player's very first uncover (`r`) move is safe—if a hole is hit on the first reveal, it relocates to the first open square from `(1, 1)` and recalculates all clues.
* **Interactive Controls:** Uncover squares, place/remove `!` warning flags, track remaining holes (`total holes - flags`), and count player moves.
