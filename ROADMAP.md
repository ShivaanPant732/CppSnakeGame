# Snake Game Roadmap (for C++ beginners)

Do these steps in order. After each one, press **Cmd+Shift+B** to check that it works before moving on.
Small working steps are much easier to fix than one big broken program.

Once a step works, save a snapshot of your code in the terminal:

```
git add snake.cpp
git commit -m "Step X working"
```

---

## Step 0: Understand the game loop

```cpp
while (!WindowShouldClose()) {   // repeats ~60 times per second until you close the window
    BeginDrawing();
    ClearBackground(black);      // wipe the screen
    // ...draw things here...
    EndDrawing();                // show the finished picture
}
```

Every frame the game wipes the screen and redraws everything.
Things look like they move because they're drawn in a slightly different place each frame.

---

## Step 1: Make a grid

Snake is played on a grid of squares. Choose a square size and a number of squares,
and calculate the window size from them.

**Hints:**
- Put these above `main()` so the whole file can use them:
  ```cpp
  const int Cellsize = 30;
  const int Cellcount = 25;
  ```
- `InitWindow(width, height, "title")` creates the window. It goes **before** the `while` loop.
- The window size is `Cellsize * Cellcount` in each direction.
- Make your own colour: `Color green = {173, 204, 96, 255};`
  (red, green, blue, opacity, each 0–255. Opacity 255 = solid, 0 = invisible.)

✅ **Goal:** a square 750×750 window in your colour.

---

## Step 2: Draw the food

The food is one square on the grid. You store its position in **grid squares**, not pixels.
For example, "column 5, row 10".

**Hints:**
- raylib has a ready-made type for an (x, y) pair: `Vector2 food = {5, 10};`
- To draw it, convert grid position to pixels by multiplying by `Cellsize`:
  ```cpp
  DrawRectangle(food.x * Cellsize, food.y * Cellsize, Cellsize, Cellsize, RED);
  ```
- This goes **between** `BeginDrawing()` and `EndDrawing()`.

✅ **Goal:** a red square sitting on the grid.

---

## Step 3: Draw the snake

The snake is a **list of squares**. The first item is the head and the last item is the tail.

**Hints:**
- Use a `std::deque`, a list where you can quickly add or remove at both ends.
  Add `#include <deque>` at the top.
  ```cpp
  deque<Vector2> snake = { {6, 9}, {5, 9}, {4, 9} };
  ```
- Draw every part with a **for loop**:
  ```cpp
  for (int i = 0; i < snake.size(); i++) {
      // draw snake[i] the same way you drew the food
  }
  ```

✅ **Goal:** a 3-square snake on screen, not moving yet.

---

## Step 4: Make the snake move

The trick is that you don't actually move every part of the snake:
1. Add a new head one square ahead, with `push_front`.
2. Remove the last tail square, with `pop_back`.

That looks like the whole snake moved forward by one square.

**Hints:**
- Store which way it's going: `Vector2 direction = {1, 0};` (right).
  Up is `{0, -1}` because y counts **downward** on screens.
- New head = old head + direction:
  ```cpp
  Vector2 newHead = { snake[0].x + direction.x, snake[0].y + direction.y };
  ```
- **Problem:** the loop runs 60 times per second, so the snake will move far too fast.
  Only move it every 0.2 seconds:
  ```cpp
  double lastMoveTime = 0;   // put this BEFORE the while loop

  // inside the loop:
  if (GetTime() - lastMoveTime >= 0.2) {
      lastMoveTime = GetTime();
      // move the snake here
  }
  ```

✅ **Goal:** the snake slides to the right and off the screen.

---

## Step 5: Control it with the arrow keys

**Hints:**
- `IsKeyPressed(KEY_UP)` is `true` on the frame the key is pressed.
  There are also `KEY_DOWN`, `KEY_LEFT` and `KEY_RIGHT`.
- When a key is pressed, change `direction`.
- **Rule:** the snake can't turn straight back into itself. If it's going right, ignore the left key:
  ```cpp
  if (IsKeyPressed(KEY_UP) && direction.y != 1) { direction = {0, -1}; }
  ```

✅ **Goal:** you can steer the snake.

---

## Step 6: Eat the food and grow

**Hints:**
- The snake has eaten when the head and the food are on the same square:
  ```cpp
  if (snake[0].x == food.x && snake[0].y == food.y) { ... }
  ```
- **To grow,** skip the `pop_back` for that one move.
  The snake gains a head without losing its tail, so it gets one square longer.
- Move the food somewhere new with random numbers:
  ```cpp
  food = { (float)GetRandomValue(0, Cellcount - 1), (float)GetRandomValue(0, Cellcount - 1) };
  ```
- **Bonus:** check that the new food spot isn't on the snake. If it is, pick again.
  A `while` loop is the tool for this.

✅ **Goal:** eating food makes the snake longer and the food jumps elsewhere.

---

## Step 7: Game over

The snake dies if its head:
1. **leaves the grid**, meaning x or y is less than `0` or greater than `Cellcount - 1`, or
2. **hits its own body**, meaning the head's position matches any other part.
   Use a for loop starting at `i = 1`, because `0` is the head itself.

**Hints:**
- Keep a variable `bool running = true;`. Only move the snake when `running` is true.
- When the snake dies, set `running = false` and reset the snake and food to their starting values.
- Start again when any arrow key is pressed.

✅ **Goal:** crashing resets the game.

---

## Step 8: Score

**Hints:**
- Keep `int score = 0;`. Add 1 each time the snake eats, and set it back to 0 on game over.
- Draw it with `TextFormat`, which builds text containing a number:
  ```cpp
  DrawText(TextFormat("Score: %i", score), 10, 10, 30, DARKGRAY);
  ```
  `%i` gets replaced by the value of `score`.

✅ **Goal:** a working Snake game! 🎉

---

## Step 9: Optional extras

- **Tidy your code** by moving the snake into a `struct Snake` with its own `Draw()` and `Update()` functions.
  Do the same for the food. This is a good way to learn how C++ organises code.
- **Sounds:** call `InitAudioDevice()` once at the start, then use `LoadSound("eat.wav")` and `PlaySound(...)`.
- **Speed up** as the score rises by making the `0.2` smaller.
- **High score** that's kept even after a game over.
- **Rounded snake squares** with `DrawRectangleRounded`.
- **Border and title** by adding space around the grid for a frame and the game name.

---

## When you get stuck

- **Reading errors:** each message starts with `snake.cpp:LINE:COLUMN`, which tells you where to look.
  Fix the **first** error only, then rebuild. One mistake can cause many errors, and they often all go away at once.
- **Common mistakes:**
  - missing `;` at the end of a line
  - a `{` without a matching `}` (or one `}` too many)
  - wrong capital letters, because C++ is case-sensitive (`ClearBackground`, not `clearBackground`)
  - forgetting `#include "raylib.h"` at the top
- **Can't remember a function name:** look it up on the raylib cheatsheet, which lists every raylib function:
  https://www.raylib.com/cheatsheet/cheatsheet.html
- **Check what a value is while the game runs:** put this inside the loop, then press **Cmd+Shift+B**.
  The values print in the VS Code terminal panel.
  ```cpp
  cout << snake[0].x << ", " << snake[0].y << endl;
  ```
