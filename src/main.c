#include <stdio.h>
#include <stdlib.h>
#include "deck.h"

void printCard(Card c) {
    printf("%s%s", ranks[c.rank], suits[c.suit]);
}

void printHand(Card hand[], int n) {
    for (int i = 0; i < n; i++) {
        printCard(hand[i]);
        if (i < n - 1) printf(" ");
    }
}

int main() {
    Deck deck;
    init_deck(&deck);
    shuffle_deck(&deck);

    Card player[10], dealer[10];
    int pCount = 0, dCount = 0;

    // draw cards for player and dealer
    player[pCount++] = *drawCard(&deck);
    player[pCount++] = *drawCard(&deck);
    dealer[dCount++] = *drawCard(&deck);
    dealer[dCount++] = *drawCard(&deck);

    printf("Your hand: ");
    printHand(player, pCount);
    printf(" (Total: %d)\n", countHand(player, pCount));

    printf("Dealer shows: ");
    printCard(dealer[0]);
    printf(" ??\n");

    // player turn
    char choice;
    while (1) {
        printf("Hit (h) or Stand (s)? ");
        scanf(" %c", &choice);

        if (choice == 'h') {
            player[pCount++] = *drawCard(&deck);
            printf("You drew: ");
            printCard(player[pCount-1]);
            printf(" (Total: %d)\n", countHand(player, pCount));

            if (countHand(player, pCount) > 21) {
                printf("You busted! Dealer wins.\n");
                return 0;
            }
        } else if (choice == 's') {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }

    // Dealer turn
    printf("\nDealer's hand: ");
    printHand(dealer, dCount);
    printf(" (Total: %d)\n", countHand(dealer, dCount));

    while (countHand(dealer, dCount) < 17) {
        dealer[dCount++] = *drawCard(&deck);
        printf("Dealer draws: ");
        printCard(dealer[dCount-1]);
        printf(" (Total: %d)\n", countHand(dealer, dCount));
    }

    int pTotal = countHand(player, pCount);
    int dTotal = countHand(dealer, dCount);

    printf("\nFinal Results:\n");
    printf("Your hand: ");
    printHand(player, pCount);
    printf(" (Total: %d)\n", pTotal);

    printf("Dealer hand: ");
    printHand(dealer, dCount);
    printf(" (Total: %d)\n", dTotal);

    if (dTotal > 21 || pTotal > dTotal) {
        printf("You win!\n");
    } else if (pTotal < dTotal) {
        printf("Dealer wins!\n");
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}
