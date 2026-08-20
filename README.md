# Blackjack (C++)

A console-based Blackjack game built in C++. Play against a dealer with standard Blackjack rules, including automatic Ace value adjustment (1 or 11) and dealer logic that hits until 17.

## Features

- Full 52-card deck generation and shuffling
- Player and dealer turns with hit/stand logic
- Automatic Ace scoring (switches from 11 to 1 to avoid busting)
- Dealer AI that stands on 17+ and hits below it
- Blackjack, bust, and push detection
- Replay option after each round

## Built With

- **C++**
- **CLion** (IDE)
- **CMake** (build system)

## How to Run

1. Clone the repository:
   ```
   git clone https://github.com/saraw0808/BlackJackGame.git
   ```
2. Open the project in CLion (or any C++ IDE that supports CMake)
3. Build and run `main.cpp`

Alternatively, compile directly with g++:
```
g++ -o blackjack main.cpp
./blackjack
```

## How to Play

- You're dealt two cards and shown your hand value
- Choose `h` to hit (draw another card) or `s` to stand
- The dealer reveals their hand and plays automatically once your turn ends
- Closest to 21 without going over wins

## What I Learned / Implemented

- Designed custom `Card` and `Hand` structs to model game state
- Implemented a Fisher-Yates-style shuffle algorithm from scratch
- Solved the classic Blackjack "soft Ace" problem — dynamically recalculating whether an Ace counts as 1 or 11 based on the current hand total

## Future Improvements

- Support for splitting and doubling down
- Betting system with a virtual balance
- Multiple decks / shoe support
