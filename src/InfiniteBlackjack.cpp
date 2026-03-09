#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

// Enum for card suits
enum Suit {
    HEARTS,
    DIAMONDS,
    CLUBS,
    SPADES
};

// Struct to represent a card
struct Card {
    int value;
    Suit suit;
};

// Function to get a random card
Card getRandomCard() {
    Card randomCard;
    // Random value between 2 and 14 (14 = Ace)
    randomCard.value = 2 + (rand() % 13);
    // Random suit
    randomCard.suit = static_cast<Suit>(rand() % 4);
    return randomCard;
}

// Function to display a card
void showCard(Card card) {
    // Print card value
    switch (card.value) {
        case 2:
            cout << "| 2 ";
            break;
        case 3:
            cout << "| 3 ";
            break;
        case 4:
            cout << "| 4 ";
            break;
        case 5:
            cout << "| 5 ";
            break;
        case 6:
            cout << "| 6 ";
            break;
        case 7:
            cout << "| 7 ";
            break;
        case 8:
            cout << "| 8 ";
            break;
        case 9:
            cout << "| 9 ";
            break;
        case 10:
            cout << "| 10 ";
            break;
        case 11:
            cout << "| J ";
            break;
        case 12:
            cout << "| Q ";
            break;
        case 13:
            cout << "| K ";
            break;
        case 14:
            cout << "| A ";
            break;
    }
    
    // Print card suit
    switch (card.suit) {
        case HEARTS:
            cout << "heart |";
            break;
        case DIAMONDS:
            cout << "diamond |";
            break;
        case CLUBS:
            cout << "club |";
            break;
        case SPADES:
            cout << "spade |";
            break;
    }
}

// Function to deal a card and update the total
void dealCardAndTotal(int& aceCount, int& total) {
    Card newCard = getRandomCard();
    showCard(newCard);
    if (newCard.value == 14) {
        aceCount++;
        total += 11;
    } else if (newCard.value >= 10) {
        total += 10;
    } else {
        total += newCard.value;
    }
    while (aceCount > 0 && total > 21) {
        aceCount--;
        total -= 10;
    }
}

// Function to check if player has blackjack (21)
bool hasBlackjack(int total) {
    if (total == 21) {
        return true;
    } else {
        return false;
    }
}

// Function to check if player has busted (over 21)
bool hasBusted(int total) {
    if (total > 21) {
        return true;
    } else {
        return false;
    }
}

void playBlackjack() {
    int playerTotal = 0;
    int dealerTotal = 0;
    int playerAceCount = 0;
    int dealerAceCount = 0;

    cout << "Your cards: ";
    // Give player two starting cards
    dealCardAndTotal(playerAceCount, playerTotal);
    cout << " ";
    dealCardAndTotal(playerAceCount, playerTotal);
    cout << endl;

    cout << "Dealer's cards: ";
    cout << "? ";
    // Give dealer one card to show, one hidden
    dealCardAndTotal(dealerAceCount, dealerTotal);
    cout << endl;

    // Player's turn
    while (true) {
        // Check if player has blackjack
        if (hasBlackjack(playerTotal)) {
            cout << "You got Blackjack! You win!\n";
            return;
        }
        
        // Check if player busted
        if (hasBusted(playerTotal)) {
            cout << "You busted! You lost.\n";
            return;
        }

        cout << "Your total: " << playerTotal << endl;
        cout << "Do you want to hit (h) or stand (s)? ";
        char choice;
        cin >> choice;

        if (choice == 'h') {
            cout << "You drew a card: ";
            // Draw another card for the player
            dealCardAndTotal(playerAceCount, playerTotal);
            cout << endl;
        } else if (choice == 's') {
            cout << "You chose to stand.\n";
            break;
        } else {
            cout << "Invalid choice. Please enter 'h' to hit or 's' to stand.\n";
        }
    }
    
    // Dealer's turn
    cout << "\nDealer's turn...\n";
    cout << "Dealer's cards: ";
    showCard(Card{0, HEARTS}); // This will show a card, but we need to get the hidden card
    // Dealer hits on 16 and below, stands on 17 and above
    while (dealerTotal < 17 && !hasBusted(dealerTotal)) {
        cout << " ";
        dealCardAndTotal(dealerAceCount, dealerTotal);
    }
    cout << endl;
    cout << "Dealer's total: " << dealerTotal << endl;
    
    // Determine winner
    if (hasBusted(dealerTotal)) {
        cout << "Dealer busted! You win!\n";
    } else if (playerTotal > dealerTotal) {
        cout << "You win!\n";
    } else if (dealerTotal > playerTotal) {
        cout << "Dealer wins!\n";
    } else {
        cout << "It's a tie!\n";
    }
}

// Main function
int main() {
    srand(time(0)); // Seed the random number generator
    playBlackjack();
    return 0;
}