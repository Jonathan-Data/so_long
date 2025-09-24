# So_long

A simple 2D game built with the MiniLibX graphics library, where the player navigates through a map collecting items to escape.

## Description

So_long is a 2D game project that introduces basic game development concepts using the MiniLibX graphics library. The player controls a character that must collect all items on the map and then reach the exit to win the game.

## Game Features

- **2D Top-down perspective**: Navigate through maps in a classic 2D view
- **Collectibles**: Gather all items before accessing the exit
- **Movement controls**: Use WASD or arrow keys to move
- **Map validation**: Ensures maps are playable and properly formatted
- **Sprite rendering**: Custom graphics for player, walls, collectibles, and exits
- **Move counter**: Displays the number of moves in the terminal

## Game Rules

1. The player must collect all collectibles (C) on the map
2. After collecting all items, the exit (E) becomes accessible
3. The game ends when the player reaches the exit
4. The player cannot move through walls (1)
5. Movement count is displayed in the terminal

## Map Format

Maps are stored as `.ber` files with the following characters:
- `0` - Empty space (walkable)
- `1` - Wall (not walkable)
- `C` - Collectible item
- `E` - Exit
- `P` - Player starting position

### Map Requirements
- Rectangular shape
- Surrounded by walls
- Contains at least one exit, one collectible, and one starting position
- Must have a valid path to all collectibles and the exit

## Project Structure

```
so_long/
├── src/           # Source code files
├── includes/      # Header files
├── maps/          # Game map files (.ber)
├── sprites/       # Game graphics/textures
├── Makefile       # Build configuration
└── README.md      # This file
```

## Installation

### Prerequisites
- GCC compiler
- Make
- MiniLibX library
- X11 development libraries (Linux)
- AppKit framework (macOS)

### Building the Game

1. Clone the repository:
```bash
git clone git@github.com:Jonathan-Data/so_long.git
cd so_long
```

2. Compile the project:
```bash
make
```

3. Run the game with a map:
```bash
./so_long maps/map.ber
```

## Usage

### Controls
- **W / ↑** - Move up
- **A / ←** - Move left  
- **S / ↓** - Move down
- **D / →** - Move right
- **ESC** - Exit game

### Running the Game
```bash
# Play with a specific map
./so_long maps/simple.ber

# The game will display:
# - The game window with the map
# - Move counter in the terminal
# - Win/lose messages
```

## Creating Custom Maps

You can create your own maps using any text editor. Follow these guidelines:

1. Use only valid characters: `0`, `1`, `C`, `E`, `P`
2. Make the map rectangular
3. Surround with walls (`1`)
4. Include exactly one player start (`P`)
5. Include at least one collectible (`C`)
6. Include exactly one exit (`E`)
7. Ensure all collectibles and exits are reachable

Example map (`example.ber`):
```
111111111
100010001
101110101
100C00101
1P0011E01
111111111
```

## Development

### Build Commands
```bash
make          # Compile the project
make clean    # Remove object files
make fclean   # Remove all generated files
make re       # Recompile everything
```

### Testing Maps
The program includes map validation that will report errors for:
- Invalid characters
- Non-rectangular maps
- Maps not surrounded by walls
- Missing required elements
- Unreachable collectibles or exits

## Graphics and Assets

The game uses custom sprites for visual elements. You can modify the sprites in the `sprites/` directory to customize the game's appearance.

## Technical Implementation

- **Graphics**: MiniLibX for rendering and window management
- **Memory management**: Proper allocation and deallocation
- **Error handling**: Comprehensive validation and error reporting
- **Map parsing**: Robust file reading and validation
- **Game logic**: State management and win condition checking

## Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/new-feature`)
3. Commit your changes (`git commit -am 'Add new feature'`)
4. Push to the branch (`git push origin feature/new-feature`)
5. Create a Pull Request

## License

This project is part of the 42 School curriculum. See the school's guidelines for usage and distribution.

## Authors

- **Jonathan-Data** - *Initial work* - [Jonathan-Data](https://github.com/Jonathan-Data)

## Acknowledgments

- 42 School for the project specifications
- MiniLibX documentation and examples
- Contributors and testers

---

*This project is part of the 42 School curriculum focusing on graphics programming and game development basics.*