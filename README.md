# 15-Puzzle Project with MFC

This project implements the classic 15-puzzle game using Microsoft Foundation Classes (MFC) with an advanced automated solver using tree-based search algorithms.

![15-Puzzle Game](images/puzzle.png)

*Figure 1: 15-Puzzle Game Interface*

## Project Overview

A complete implementation of the 15-puzzle game featuring both manual gameplay and an intelligent automated solver that uses tree search algorithms to find solutions efficiently.

## Code Structure

### Core Classes

#### 1. `mypoint` Class

- Manages X and Y coordinates

-`SetPoint` method for position setting

#### 2. `Bpuzzle` Class

- Core game logic and puzzle state management
- Movement handling and game state validation

#### 3. `Tree` and `node` Classes (Namespace: `Mytree`)

- Advanced tree-based search algorithms
- State space exploration for puzzle solving

### Key Features

-**Movement Management**: Move empty cell in four directions (up, right, down, left)

-**Visual Rendering**: Draw puzzle using MFC CDC

-**Scrambling**: Generate random move sequences for game start

-**Solution Checking**: Verify if puzzle is solved

-**Advanced Solver**: Tree-based search algorithms with multiple strategies

## Tree-Based Solver System

### Architecture

The solver uses a sophisticated tree structure to explore possible moves:

```cpp

namespace Mytree {

    classnode {

    public:

        Bpuzzle data;

        node *up,*next[4];  // Tree structure with 4 possible moves

        string career;       // Move sequence history

    };

  

    classTree {

        node *first;

    public:

        stringbuild(node*tmp,introwup,introwdown,intfloor = 10);

        stringbuildNrow(node*tmp,introwup,introwdown,introw,int*a,intfloor = 10);

        stringbuildTrow(node*tmp,introwup,introwdown,introw,intfloor = 10);

        boolisrepeat(node*main);

        voiddeleter(node*tmp);

    };

}

```

### Solver Algorithms

#### 1. **General Search** (`build` method)

- Explores all possible moves up to specified depth
- Uses depth-limited search with cycle detection
- Returns first found solution sequence

#### 2. **Row-Focused Search** (`buildNrow` method)

- Targets specific rows containing certain numbers
- Constrained movement within row boundaries
- Efficient for partial solutions

#### 3. **Row Completion** (`buildTrow` method)

- Focuses on completing specific rows
- Uses `rowisT` method to check row completion
- Optimized for final solution phases

### Key Solver Features

-**Cycle Detection**: `isrepeat` method prevents infinite loops

-**Depth Limiting**: Configurable search depth prevents explosion

-**Move History**: `career` string tracks solution path

-**Memory Management**: Automatic tree cleanup with `deleter` method

## Automated Solver Implementation

The main solver button handler implements a multi-phase approach:

```cpp

void CpuzzleDlg::OnBnClickedBsolve() {

    Tree t1(p1);

    node puz;

    puz.data = p1;

  

    while(!puz.data.issolved()) {

        // Phase 1: Scrambling to escape local minima

        if(count !=0) {

            s += t = puz.data.scrambling(20,NULL);

        }

    

        // Phase 2-7: Row-by-row solution using tree search

        s += t = t1.buildNrow(&puz,1,3,3, row,20);

        s += t = t1.buildNrow(&puz,0,2,2, row,20);

        s += t = t1.buildTrow(&puz,0,1,0,20);

        // ... more phases

    

        count++;

        if(count ==10) { // Timeout after 10 attempts

            AfxMessageBox("not solved");

            return;

        }

    }

  

    // Execute solution with visualization

    for(int i = 0; i <s.length(); i++) {

        p1.move(s[i] -'0');

        p1.Draw(GetDC());

        Sleep(1000);

    }

}

```

![Solver Demo](images/solver-animation.gif)

*Figure 2: Solver in Action*

## Usage Instructions

### Manual Gameplay:

-**Arrow Keys**: Move tiles manually

-**Visual Feedback**: Real-time puzzle rendering

### Automated Solving:

-**Solve Button**: Triggers the tree-based solver

-**Multi-Phase**: Row-by-row solution approach

-**Visual Execution**: Animated solution display

-**Status Updates**: Real-time progress reporting

## Prerequisites

- Microsoft Visual Studio with MFC support
- Standard MFC libraries
- Windows SDK

## Project Structure

```

15-puzzle-mfc/

├── README.md

├── src/

│   ├── Bpuzzle.h/cpp      # Main puzzle logic

│   ├── mypoint.h          # Coordinate management

│   ├── Tree.h             # Tree search algorithms

│   └── puzzleDlg.h/cpp    # MFC dialog and solver UI

├── images/                # Screenshots and diagrams

└── docs/                  # Additional documentation

```

## Compilation and Execution

1. Open the project in Visual Studio
2. Ensure MFC support is enabled in project configuration
3. Compile and run the project
4. Use the interface to play manually or trigger the solver

## Technical Features

-**Efficient State Representation**: Compact byte storage

-**Intelligent Search**: Tree algorithms with pruning

-**Cycle Prevention**: Duplicate state detection

-**Memory Management**: Proper tree cleanup

-**Visual Feedback**: Animated solution execution

## Algorithm Complexity

-**State Space**: 16! possible puzzle states

-**Search Depth**: Configurable (default: 10 moves)

-**Memory Usage**: Tree grows exponentially but pruned

-**Performance**: Optimized for typical 15-puzzle instances

## Future Enhancements

-**Advanced Heuristics**: A* search with better evaluation functions

-**Parallel Processing**: Multi-threaded tree search

-**Machine Learning**: Neural network-based move prediction

-**Optimization**: More efficient memory usage patterns

-**Extended UI**: Solution step visualization and analysis

## License

This project is developed for educational purposes using MFC framework.

## Contributing

The modular architecture allows for easy extension of solver algorithms or UI components. The tree-based approach provides a foundation for implementing more advanced search strategies.
