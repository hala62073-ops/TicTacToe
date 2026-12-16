
```mermaid
flowchart TD
    A([Start]) --> B[Initialize 3x3 Board]
    B --> C[Display Board]
    C --> D[Human Player Chooses a Cell]
    D --> E{Is Move Valid?}
    E -- No --> D
    E -- Yes --> F[Place X on Board]
    F --> G{Check Game Result}
    G -- Player Wins --> H[Display Player Wins]
    G -- Draw --> I[Display Draw]
    G -- Continue --> J{Select Difficulty}
    J -- Easy --> K[Choose Random Move]
    J -- Unbeatable --> L[Run Minimax Algorithm]
    K --> M[Place O on Board]
    L --> M
    M --> N{Check Game Result}
    N -- Computer Wins --> O[Display Computer Wins]
    N -- Draw --> I
    N -- Continue --> C
    H --> P([End])
    I --> P
    O --> P
```
