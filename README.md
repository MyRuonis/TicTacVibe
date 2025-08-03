# TicTacVibe

TicTacToe game creation and algorithm comparison using vibe coding vs my head.

Used GitHub Copilot (GPT-4.1) extension in agent mode for vscode to create the game framework and implement algorithms.

## Round 1

**BestAI** - asked to produce the best possible algorithm for tictactoe. Seems to use minimax, however I'm still able to beat it by hand.

**KristisAI_1** - my minimax implementation.

```
Results after 1000 games:
Player 1 (X): BestAI
Player 2 (O): KristisAI_1
Player 1 (X) wins: 500
Player 2 (O) wins: 0
Draws: 500
```

## Round 2

**BestAI2** - asked for an optimal solution. Seems to perform worse...

**KristisAI_2** - fixing some mistakes.

```
Results after 100 games:
Player 1 (X): BestAI
Player 2 (O): BestAI2
Player 1 (X) wins: 50
Player 2 (O) wins: 0
Draws: 50
```

```
Results after 100 games:
Player 1 (X): BestAI2
Player 2 (O): KristisAI_2
Player 1 (X) wins: 50
Player 2 (O) wins: 50
Draws: 0
```

```
Results after 100 games:
Player 1 (X): BestAI
Player 2 (O): KristisAI_2
Player 1 (X) wins: 50
Player 2 (O) wins: 50
Draws: 0
```

## Round 3

**NeverLoseAI** - asked to create an algorithm which would never lose against my fixed KristisAI_3 algorithm.

**KristisAI_3** - now should be a bugless working minmax implementation - meaning it should never lose.

Firstly, I checked if the algorithm seems to play the perfect game and it does.
```
Results after 3 games:
Player 1 (X): Human
Player 2 (O): KristisAI_3
Player 1 (X) wins: 0
Player 2 (O) wins: 0
Draws: 3
```

The fun part.
```
Results after 100 games:
Player 1 (X): BestAI
Player 2 (O): KristisAI_3
Player 1 (X) wins: 0
Player 2 (O) wins: 100
Draws: 0

Results after 100 games:
Player 1 (X): BestAI2
Player 2 (O): KristisAI_3
Player 1 (X) wins: 0
Player 2 (O) wins: 100
Draws: 0

Results after 100 games:
Player 1 (X): KristisAI_3
Player 2 (O): NeverLoseAI
Player 1 (X) wins: 100
Player 2 (O) wins: 0
Draws: 0
```

After more "vibing":
```
Results after 100 games:
Player 1 (X): KristisAI_3
Player 2 (O): NeverLoseAI
Player 1 (X) wins: 76
Player 2 (O) wins: 0
Draws: 24
```

While asking it to identify and fix more problems - it just starts removing random stuff.

![weirdo.png](weirdo.png)

In the end it fixes the algorithm:
```
Results after 1000 games:
Player 1 (X): KristisAI_3
Player 2 (O): NeverLoseAI
Player 1 (X) wins: 0
Player 2 (O) wins: 0
Draws: 1000
```

## Final results

```
AI Rating Table (100 games per matchup, both sides):
AI Name           | W   | L   | D   | Win%  |
------------------+-----+-----+-----+-------+
RandomAI          | 418 | 670 | 112 | 34.83 |
BestAI            | 421 | 538 | 241 | 35.08 |
KristisAI_1       | 269 | 808 | 123 | 22.42 |
BestAI2           | 224 | 867 | 109 | 18.67 |
KristisAI_2       | 378 | 794 | 28  | 31.50 |
KristisAI_3       | 984 | 0   | 216 | 82.00 |
NeverLoseAI       | 963 | 0   | 237 | 80.25 |
```

# Conclusion

Vibe coding is legit, but you need to manage it quite a bit.