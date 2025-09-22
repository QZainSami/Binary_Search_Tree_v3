# 🌳 Binary Tree Adventure Game

A comprehensive C++ game demonstrating Binary Search Tree data structures and algorithms. This project is designed as an educational tool for learning DSA concepts through interactive gameplay.

## 🎮 Game Features

### 1. 🎯 Number Guessing Game

- Find hidden numbers in a Binary Search Tree
- Uses BST properties for efficient searching
- Progressive difficulty with levels
- Limited lives system

### 2. 🔨 Tree Building Challenge

- Visual demonstration of BST construction
- Step-by-step insertion process
- Shows tree structure after each insertion
- Educational tree visualization

### 3. 🧭 Tree Traversal Quiz

- Test knowledge of different traversal methods
- Inorder (Left-Root-Right)
- Preorder (Root-Left-Right)
- Postorder (Left-Right-Root)
- Interactive quiz format

### 4. 🔍 Search Mission

- Practice searching in Binary Search Trees
- Mix of existing and non-existing elements
- Perfect accuracy challenges
- Score-based progression

## 📚 Learning Objectives

This game teaches:

- **Binary Search Tree Properties**: Left subtree < Root < Right subtree
- **Tree Traversals**: Inorder, Preorder, Postorder, Level-order
- **Search Operations**: Efficient searching in BSTs
- **Insertion/Deletion**: Tree modification operations
- **Tree Analysis**: Height calculation, node counting
- **Algorithm Complexity**: Understanding O(log n) operations

## 🛠 Technical Implementation

### Data Structures Used:

- **Template-based BST**: Generic implementation supporting different data types
- **Dynamic Memory Management**: Proper allocation/deallocation
- **STL Containers**: Vectors, queues for traversals
- **Random Number Generation**: Modern C++ random facilities

### Key Algorithms:

- BST Insertion with recursive helper
- BST Deletion with three cases handling
- Recursive and iterative traversals
- Tree height calculation
- Node counting algorithms

### Design Patterns:

- **Template Programming**: Reusable BST for any comparable type
- **RAII**: Automatic resource management
- **Separation of Concerns**: Game logic separated from data structure
- **Modular Design**: Header/implementation separation

## 🔧 Compilation & Setup

### Prerequisites:

- C++17 compatible compiler (g++, clang++, MSVC)
- Make utility (optional but recommended)

### Build Instructions:

#### Using Makefile (Recommended):

```bash
# Build the game
make

# Build and run
make run

# Debug build
make debug

# Clean build files
make clean
```

#### Manual Compilation:

```bash
# Compile all files
g++ -std=c++17 -Wall -Wextra -O2 -o tree_game main.cpp Game.cpp

# Run the game
./tree_game
```

#### Windows (Visual Studio):

```cmd
cl /EHsc /std:c++17 main.cpp Game.cpp /Fe:tree_game.exe
tree_game.exe
```

## 🎯 Game Mechanics

### Scoring System:

- **Number Guessing**: 10 points per correct guess × level
- **Tree Building**: 20 points × level for completion
- **Traversal Quiz**: 30 points × level for correct answer
- **Search Mission**: 15 points per correct search
- **Perfect Bonus**: 50 points for perfect performance

### Progression System:

- **Lives**: Start with 3 lives, lose on wrong guesses
- **Levels**: Increase difficulty and point multipliers
- **Statistics**: Track total score and games played

## 📁 Project Structure

```
📦 Binary Tree Adventure Game
├── 📜 BinaryTree.h          # Template BST implementation
├── 📜 Game.h                # Game class declarations
├── 📜 Game.cpp              # Game logic implementation
├── 📜 main.cpp              # Program entry point
├── 📜 Makefile              # Build configuration
└── 📜 README.md             # Project documentation
```

## 🧪 Testing the Implementation

The game includes built-in validation for all BST operations:

### Test Cases Covered:

1. **Insertion**: Duplicate handling, proper BST property maintenance
2. **Search**: Existing/non-existing elements
3. **Deletion**: Leaf nodes, single child, two children cases
4. **Traversals**: Correctness of all four traversal methods
5. **Edge Cases**: Empty trees, single nodes, unbalanced trees

### Manual Testing:

Run different game modes to verify:

- BST maintains sorted property in inorder traversal
- Search operations return correct results
- Tree building shows proper structure
- Memory management (no leaks)

## 🎓 Educational Value

### For Students:

- **Interactive Learning**: Hands-on experience with BST operations
- **Visual Understanding**: See how trees are built step-by-step
- **Algorithm Practice**: Test traversal and search knowledge
- **Code Structure**: Learn professional C++ organization

### For Instructors:

- **Teaching Tool**: Demonstrate abstract concepts visually
- **Assignment Base**: Extend with additional features
- **Code Review**: Excellent example of clean C++ code
- **Assessment**: Use game performance to gauge understanding

## 🚀 Possible Extensions

### Advanced Features:

1. **AVL Trees**: Self-balancing tree implementation
2. **Red-Black Trees**: Another self-balancing variant
3. **Tree Visualization**: ASCII art tree display
4. **File I/O**: Save/load game progress
5. **Multiplayer**: Competitive tree-building races
6. **More Data Types**: String-based word games
7. **Graph Integration**: Expand to graph algorithms

### Performance Enhancements:

1. **Iterative Implementations**: Non-recursive alternatives
2. **Memory Pool**: Custom memory management
3. **Thread Safety**: Multi-threaded operations
4. **Benchmarking**: Performance measurement tools

## 📝 Assignment Ideas

### Beginner Level:

1. Add a new traversal quiz question type
2. Implement tree depth calculation
3. Add input validation for user entries
4. Create a help system with BST explanations

### Intermediate Level:

1. Implement tree balancing operations
2. Add tree comparison functionality
3. Create a tree serialization system
4. Implement predecessor/successor finding

### Advanced Level:

1. Convert to AVL or Red-Black tree
2. Add tree visualization with graphics
3. Implement persistent data structure
4. Create a complete tree algorithm library

## 🐛 Known Issues & Limitations

### Current Limitations:

1. **Platform Specific**: Clear screen commands vary by OS
2. **Console Only**: No graphical interface
3. **Integer Only**: Current implementation uses int type
4. **No Persistence**: Game state not saved between sessions

### Potential Issues:

1. **Input Validation**: Limited error handling for invalid input
2. **Memory**: Very large trees may cause stack overflow in recursion
3. **Random Numbers**: Possible duplicate generation in edge cases

## 👥 Contributing

Feel free to enhance this educational project:

1. **Fork** the repository
2. **Create** a feature branch
3. **Implement** your improvements
4. **Test** thoroughly
5. **Submit** a pull request

### Contribution Ideas:

- Additional game modes
- Better user interface
- Performance optimizations
- More data structure variants
- Educational content expansion

## 📄 License

This project is created for educational purposes. Feel free to use, modify, and distribute for learning and teaching DSA concepts.

---

**Happy Learning! 🎓🌳**

_"The best way to learn data structures is to play with them!"_
