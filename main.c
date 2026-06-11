#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define HAND_SIZE 12

typedef struct {
    int value;
    char suit;
    int hidden;
} Card; 

typedef struct {
    Card cards[HAND_SIZE];
    int count;
} Hand;

typedef struct {
    Card cards[DECK_SIZE];
    int nextCard;
} Deck;

void bidMenu(int player_balance);
void game(int current_bid, int player_balance);
void hit(Deck *deck, Hand *hand, int hidden);
void displayGame(Hand player, Hand dealer);
void printHand(Hand hand);
void printCard(Card card);
int getHandValue(Hand hand);
void dealerTurn(Deck *deck, Hand *dealer);
int playerTurn(Deck *deck, Hand *player, Hand *dealer);
int checkWinner(Hand player, Hand dealer);
Deck *createDeck();
Hand *createHand();
void initDeck(Deck *deck);
void shuffleDeck(Deck *deck);

int main() {
    int answer;
    int player_balance = 100;

    printf("Welcome to our blackjack game!\n");
    printf("Choose your option: play (1), quit (2): ");
    scanf("%d", &answer);

    switch (answer) {
        case 1:
            bidMenu(player_balance);
            break;
        default:
            break;
    }

    return 0;
}

void bidMenu(int player_balance) {
    int current_bid;

    printf("How much do you want to bid? Current balance: %d\n", player_balance);
    scanf("%d", &current_bid);

    if (current_bid > player_balance) {
        printf("You can't afford that amount.\n");
        bidMenu(player_balance);
    } else if (current_bid <= 0) {
        printf("Amount must be bigger than 0.\n");
        bidMenu(player_balance);
    } else {
        game(current_bid, player_balance);
    }
}

void initDeck(Deck *deck) {
    char suits[4] = {'H', 'D', 'C', 'S'};

    int index = 0;

    for (int s = 0; s < 4; s++)
    {
        for (int value = 1; value <= 13; value++)
        {
            deck->cards[index].value = value;
            deck->cards[index].suit = suits[s];
            deck->cards[index].hidden = 0;

            index++;
        }
    }

    deck->nextCard = 0;
}

void shuffleDeck(Deck *deck) {
    srand(time(NULL));

    for (int i = 0; i < DECK_SIZE; i++)
    {
        int random = rand() % DECK_SIZE;

        Card temp = deck->cards[i];

        deck->cards[i] = deck->cards[random];

        deck->cards[random] = temp;
    }
}

Deck *createDeck() {
    Deck *deck = malloc(sizeof(Deck));

    if (deck == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    initDeck(deck);
    shuffleDeck(deck);

    return deck;
}

Hand *createHand() {
    Hand *hand = malloc(sizeof(Hand));

    if (hand == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    hand->count = 0;
    return hand;
}

void game(int current_bid, int player_balance) {
    
    Deck *deck = createDeck();
    Hand *player = createHand();
    Hand *dealer = createHand();

    hit(deck, player, 0);
    hit(deck, dealer, 0);
    hit(deck, player, 0);
    hit(deck, dealer, 1);

    int playerResult = playerTurn(deck, player, dealer);
    int winStreak = 0;
    int winTreshold = 95 - winStreak * 5;
    int coutingProbability = rand() % 100;


    if (playerResult == 2) {
        printf("\nBlackjack payout!\n");
        player_balance -= current_bid;
        player_balance += current_bid * 2.5;
    } else if (playerResult == 1) {
        dealer->cards[1].hidden = 0;

        dealerTurn(deck, dealer);

        displayGame(*player, *dealer);

        int winnerResult = checkWinner(*player, *dealer);

        if (winnerResult == 0) {
                player_balance -= current_bid;
            } else if (winnerResult == 1) {
                player_balance -= current_bid;
                player_balance += current_bid * 2;
            } else {
                player_balance -= current_bid;
                player_balance += current_bid;
            }
    } else {
        player_balance -= current_bid;
    }

    printf("\nCurrent balance: %d\n", player_balance);

    int answer;
    if(player_balance == 0) {
        printf("You are poor get the hell out of my casino");
        answer = 2;
    }else if (playerResult == 1){
        if (coutingProbability > winTreshold){
            printf("You are couting card get the hell out of my casino !");
            answer = 2;
        }else {
           printf("Want to play again? yes (1), no (2): ");
            scanf("%d", &answer); 
        }
    }else {
        printf("Want to play again? yes (1), no (2): ");
        scanf("%d", &answer);
    }

    if (answer == 1) {
        bidMenu(player_balance);
    }

    free(deck);
    free(player);
    free(dealer);
}

void hit(Deck *deck, Hand *hand, int hidden) {
    if (deck->nextCard >= DECK_SIZE) {
        printf("Not enough cards in the deck.\n");
        return;
    }

    hand->cards[hand->count] = deck->cards[deck->nextCard];
    hand->cards[hand->count].hidden = hidden;

    hand->count++;
    deck->nextCard++;
}

int playerTurn(Deck *deck, Hand *player, Hand *dealer) {
    char choice;

    while (1) {
        displayGame(*player, *dealer);

        if (getHandValue(*player) > 21) {
            printf("More than 21, you lost.\n");
            return 0;
        }else if (getHandValue(*player) == 21) {
            printf("You've hit 21, BLACKJACK ! You win !");
            return 2;
        }

        printf("\nHit or Stand? (h/s): ");
        scanf(" %c", &choice);

        if (choice == 'h') {
            hit(deck, player, 0);
        } else if (choice == 's') {
            return 1;
        }
    }
}

void dealerTurn(Deck *deck, Hand *dealer) {
    while (getHandValue(*dealer) <= 16) {
        hit(deck, dealer, 0);
    }
}

int checkWinner(Hand player, Hand dealer) {
    int playerScore = getHandValue(player);
    int dealerScore = getHandValue(dealer);

    printf("\nPlayer score: %d\n", playerScore);
    printf("Dealer score: %d\n", dealerScore);

    if (playerScore > 21) {
        printf("You bust, you lost.\n");
        return 0;
    } else if (dealerScore > 21) {
        printf("Dealer busted, you won.\n");
        return 1;
    } else if (playerScore > dealerScore) {
        printf("You won.\n");
        return 1;
    } else if (playerScore < dealerScore) {
        printf("You lost.\n");
        return 0;
    } else {
        printf("Draw.\n");
        return 2;
    }
}

void displayGame(Hand player, Hand dealer) {
    printf("\n===== BLACKJACK =====\n");

    printf("Dealer: ");
    printHand(dealer);

    printf("Player: ");
    printHand(player);
}

void printHand(Hand hand) {
    for (int i = 0; i < hand.count; i++) {
        printCard(hand.cards[i]);
    }
    printf("\n");
}

void printCard(Card card) {
    if (card.hidden) {
        printf("[??] ");
        return;
    }

    if (card.value == 1) {
        printf("[A%c] ", card.suit);
    } else if (card.value == 11) {
        printf("[J%c] ", card.suit);
    } else if (card.value == 12) {
        printf("[Q%c] ", card.suit);
    } else if (card.value == 13) {
        printf("[K%c] ", card.suit);
    } else {
        printf("[%d%c] ", card.value, card.suit);
    }
}

int getHandValue(Hand hand) {
    int total = 0;
    int aces = 0;

    for (int i = 0; i < hand.count; i++) {
        if (hand.cards[i].hidden) {
            continue;
        }

        if (hand.cards[i].value == 1) {
            total += 11;
            aces++;
        } else if (hand.cards[i].value > 10) {
            total += 10;
        } else {
            total += hand.cards[i].value;
        }
    }

    while (total > 21 && aces > 0) {
        total -= 10;
        aces--;
    }

    return total;
}