#include "deck.h"
#include <stdlib.h>
#include <time.h>

const char* ranks[] = {
    "A", "2", "3", "4", "5", "6", "7",
    "8", "9", "10", "J", "Q", "K"
};

const char* suits[] = { "S", "C", "D", "H" };

const int faceValues[] = {
    11, 2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10
};

void init_deck(Deck* deck)
{
    for (int i = 0; i < 52; i++)
    {
        deck->cards[i].rank = i % 13;
        deck->cards[i].suit = i / 13;
    }
    deck->top = 0;
}

void shuffle_deck(Deck* deck)
{
    srand(time(NULL));
    for (int i = 51; i > 0; i--)
    {
        int j = rand() % (i + 1);
        Card temp = deck->cards[i];
        deck->cards[i] = deck->cards[j];
        deck->cards[j] = temp;
    }
}

Card* drawCard(Deck* deck)
{
    if (deck->top >= 52) return NULL;
    return &(deck->cards[deck->top++]);
}

int countHand(Card hand[], int n)
{
    int total = 0, aces = 0;

    for (int i = 0; i < n; i++)
    {
        total += faceValues[hand[i].rank];
        if (faceValues[hand[i].rank] == 11) aces++;
    }

    while (total > 21 && aces > 0)
    {
        total -= 10;
        aces--;
    }

    return total;
}
