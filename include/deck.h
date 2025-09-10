#ifndef DECK_H
#define DECK_H

extern const char* ranks[13];
extern const char* suits[4];

typedef struct
{
    int rank; // 0..12
    int suit; // 0..3
} Card;

typedef struct 
{
    Card cards[52];
    int top;
} Deck;

void init_deck(Deck* deck);
void shuffle_deck(Deck* deck);
Card* drawCard(Deck* deck);
int countHand(Card cards[], int n);

#endif
