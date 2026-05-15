# Othello Game

A C implementation of the classic Othello (Reversi) board game with a graphical user interface.

## Project Structure

```
.
├── include/          # Header files
│   ├── board.h      # Board state and management
│   ├── game.h       # Game logic
│   ├── gui.h        # GUI components
│   └── moves.h      # Move validation and generation
├── src/             # Source files
│   ├── board.c
│   ├── game.c
│   ├── gui.c
│   ├── main.c
│   └── moves.c
├── build/           # Build directory (generated)
└── Makefile         # Build configuration
```

## Building

To compile the project:

```bash
make
```

To clean build artifacts:

```bash
make clean
```

## Running

After building, run the game:

```bash
./othello
```

## Features

- Full Othello/Reversi game implementation
- Graphical user interface
- Game logic with move validation
- Board state management

## Requirements

- C compiler (gcc, clang, or compatible)
- Make build tool
- Graphics library (if using GUI)


## Contributing

Contributions are welcome! To contribute:

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

Please ensure your code follows the existing style and includes appropriate comments.
