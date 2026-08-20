#include <iostream>
#include <vector>
#include <ctime>
#include <random>
#include <string>

using namespace std;

//Structs Card and Hand
struct Card {
    char suit; //We use H, S, C, D for the suits
    string value; //We use 1-13 for values, 1 being A, 11 being J, 12 being Q, 13 being K
    int rank; //J, Q, K are 10 points, 2-10 are the same as the value, and A can be either 1 or 11 depending on the hand
};

struct Hand {
    vector<Card> cards;
    int current_value;
};

//Declaring functions
void PrintCardInfo(Card card);
vector<Card> CreateDeck();
void ShuffleDeck(vector<Card>& deck);
Card DealCard(vector<Card>& deck);
void PlayerTurn(Hand& player_hand, vector<Card>& deck, int& value, bool& game_state);
void DealerTurn(Hand& dealer_hand, vector<Card>& deck, int& value, bool& game_state);
void CheckAceValue(Hand& hand, int& value);

int main() {
    //Variable for play again
    bool play_again = true;

    while (play_again) {
        //Creates deck
        vector<Card> deck = CreateDeck();

        //Shuffles deck
        ShuffleDeck(deck);

        //Deals 2 player cards, deals 2 dealer cards
        Card p1 = DealCard(deck);
        Card p2 = DealCard(deck);
        Card d1 = DealCard(deck);
        Card d2 = DealCard(deck);

        //Establishes player and dealer hands
        Hand playerHand;
        Hand dealerHand;

        //Adds player cards to the hand
        playerHand.cards.push_back(p1);
        playerHand.cards.push_back(p2);
        //Finds value of this hand
        playerHand.current_value = p1.rank + p2.rank;
        //Checks if both cards are aces and changes one value to 1
        CheckAceValue(playerHand, playerHand.current_value);

        int playerHand_value = playerHand.current_value;

        //Adds dealer cards to the hand
        dealerHand.cards.push_back(d1);
        dealerHand.cards.push_back(d2);
        //Finds value of this hand
        dealerHand.current_value = d1.rank + d2.rank;
        //Checks if both cards are aces
        CheckAceValue(dealerHand, dealerHand.current_value);

        int dealerHand_value = dealerHand.current_value;

        //Prints the cards
        cout << "Player. Your hand is " << endl;
        PrintCardInfo(playerHand.cards[0]);
        PrintCardInfo(playerHand.cards[1]);
        cout << "The value of your hand is " << playerHand_value << endl;

        //The game state bool helps determine if the game has been completed
        //True means game is still going
        bool game_state;
        //This code checks the case if the player gets a blackjack off the flop
        if (playerHand_value == 21) {
            cout << "Blackjack! You win. " << endl;
            game_state = false;
        }
        else {
            game_state = true;
        }
        cout << endl;

        cout << "Dealer. Their hand is " << endl;
        PrintCardInfo(dealerHand.cards[0]);
        cout << "The value of their hand is " << dealerHand.cards[0].rank << endl;
        cout << endl;

        //Players turn
        PlayerTurn(playerHand, deck, playerHand_value, game_state);
        //Runs if game is not over
        if (game_state) {
            //Dealer turn
            cout << "The dealers other card is: " << endl;
            PrintCardInfo(dealerHand.cards[1]);
            if (dealerHand_value == 21) {
                cout << "Blackjack. The dealer has won. " << endl;
                game_state = false;
            }
            else {
                cout << "Their value is now: " << dealerHand_value << endl;
                cout << endl;
                //This runs until the dealer wins, busts, or reaches 17
                DealerTurn(dealerHand, deck, dealerHand_value, game_state);
            }
        }
        //Runs to find out which hand is greater if game has not ended yet
        if (game_state) {
            cout << "Final player value: " << playerHand_value << endl;
            cout << "Final dealer value: " << dealerHand_value << endl;
            if (playerHand_value > dealerHand_value) {
                cout << "You won. " << endl;
            }
            else if (playerHand_value < dealerHand_value) {
                cout << "The dealer has won. " << endl;
            }
            else {
                cout << "Push, no one has won. " << endl;
            }
        }

        //Asks user if they want to play again
        string answer;
        cout << "Do you want to play again? y/n" << endl;
        cin >> answer;
        if (answer == "y") {
            play_again = true;
        }
        else {
            play_again = false;
        }
    }
}

//Prints the information of a card
void PrintCardInfo(Card card) {
    cout << card.value << " " << card.suit << endl;
}

//Creates deck of cards (vector)
vector<Card> CreateDeck() {
    vector<Card> deck;

    //Runs 4 times to establish the 4 suites
    for (int i = 0; i < 4; i++) {
        //Runs 13 times to establish the value of the card
        for (int j = 1; j <= 13; j++) {
            //Declares card c
            Card c;
            if (i == 0) {
                c.suit = 'H';
            }
            else if (i == 1) {
                c.suit = 'D';
            }
            else if (i == 2) {
                c.suit = 'C';
            }
            else {
                c.suit = 'S';
            }

            //Puts letters to values and gives rank
            if (j == 1) {
                c.value = "A";
                //Fix case where it can rank as 11 or 1
                c.rank = 11;
            }
            else if (j == 11) {
                c.value = "J";
                c.rank = 10;
            }
            else if (j == 12) {
                c.value = "Q";
                c.rank = 10;
            }
            else if (j == 13) {
                c.value = "K";
                c.rank = 10;
            }
            else {
                c.value = to_string(j);
                c.rank = j;
            }

            //Adds c card to the deck
            deck.push_back(c);
        }
    }
    return deck;
}

//Shuffles deck of cards
void ShuffleDeck(vector<Card>& deck) {
    //Initialize random seed
    srand(time(0));

    //This goes through the entire deck and shuffles it using random numbers
    for (int i = 0; i < deck.size(); i++) {
        //This gets a random value and the range decreases by one each time
        int random = (rand() % (deck.size() - i)) + i;

        //This swaps the positions
        Card temp = deck[random];
        deck[random] = deck[i];
        deck[i] = temp;
    }
}

//Deals one card
Card DealCard(vector<Card>& deck) {
    //This chooses the card that will be delt
    //It chooses the card at the end of the deck
    Card dealt_card = deck[deck.size() - 1];

    //This will remove the card from the end of the deck
    //The setback of this is that the player will only be able to play with one deck of cards
    deck.pop_back();

    //This returns the card
    return dealt_card;
}

//Runs player turn
void PlayerTurn(Hand& player_hand, vector<Card>& deck, int& value, bool& game_state) {
    bool turn_over = false;
    while (value < 21 && turn_over == false) {
        //Asks them if they want to hit or stand
        string answer;
        cout << "Do you want to hit or stand? 'h' for hit and 's' for stand. " << endl;
        cin >> answer;

        if (answer == "h") {
            //Runs if player decides to hit
            //Adds new card to the hand
            Card new_card = DealCard(deck);
            player_hand.cards.push_back(new_card);

            //Prints new card
            cout << "Your new card is: ";
            PrintCardInfo(new_card);

            //Prints value of hand
            //Checks whether ace should be 1 or 11
            value += new_card.rank;
            //If total is over 21, aces goes from 11->1
            CheckAceValue(player_hand, value);

            player_hand.current_value = value;
            cout << "The value is now " << value << endl;

            //Tells them they bust if their value goes over 21
            if (value > 21) {
                cout << "Game over. You bust. " << endl;
                game_state = false;
            }
            //Tells them they won if their value is 21
            if (value == 21) {
                cout << "Blackjack! You win. " << endl;
                game_state = false;
            }
        }
        else {
            turn_over = true;
        }
    }
}

//Runs dealer turn
void DealerTurn(Hand& dealer_hand, vector<Card>& deck, int& value, bool& game_state) {
    while (value < 21) {
        //Runs until value is 21
        //Adds new card to the hand
        //Makes sure dealer can't hit on 17 or over
        if (value < 17) {
            Card new_card = DealCard(deck);
            dealer_hand.cards.push_back(new_card);

            //Checks whether ace should be 1 or 11
            value += new_card.rank;
            //If total is over 21, aces goes from 11->1
            CheckAceValue(dealer_hand, value);

            dealer_hand.current_value = value;

            //Prints new card
            cout << "Their new card is: " << endl;
            PrintCardInfo(new_card);
            cout << "Their value is now " << value << endl;
            cout << endl;
        }
        //This stops the loop when dealer ends on 17-20
        else {
            break;
        }
        //Blackjack
        if (value == 21) {
            cout << "The dealer has won. " << endl;
            game_state = false;
            break;
        }
        //Bust
        if (value > 21) {
            cout << "They bust. You won. " << endl;
            game_state = false;
            break;
        }

    }
}

void CheckAceValue(Hand& hand, int& value) {
    for (Card &c : hand.cards) {
        if (value > 21 && c.value == "A" && c.rank == 11) {
            c.rank = 1; //converts ace
            value -= 10; //adjusts total
        }
    }
}

