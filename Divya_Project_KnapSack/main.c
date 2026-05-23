/*
 * Fractional Knapsack - Greedy Algorithm
 * Problem: Maximize profit while loading a truck with limited capacity.
 * Items can be taken as fractions (grains, liquids, raw materials).
 *
 * Strategy: Sort items by value/weight ratio (descending), then greedily
 * pick items (or fractions) until the truck is full.
 */

#include <stdio.h>
#include <stdlib.h>

/* Structure to represent a cargo item */
typedef struct {
    int    id;
    double weight;
    double value;
    double ratio;   /* value per unit weight */
} Item;

/* Comparator for qsort: sorts by ratio descending */
int compareByRatio(const void *a, const void *b) {
    const Item *itemA = (const Item *)a;
    const Item *itemB = (const Item *)b;
    if (itemB->ratio > itemA->ratio) return  1;
    if (itemB->ratio < itemA->ratio) return -1;
    return 0;
}

/*
 * fractionalKnapsack
 * ------------------
 * items    : array of Item structs
 * n        : number of items
 * capacity : max weight the truck can carry
 *
 * Returns  : maximum profit achievable
 */
double fractionalKnapsack(Item items[], int n, double capacity) {
    /* Step 1: Compute value/weight ratio for each item */
    for (int i = 0; i < n; i++) {
        items[i].ratio = items[i].value / items[i].weight;
    }

    /* Step 2: Sort items by ratio (highest first) */
    qsort(items, n, sizeof(Item), compareByRatio);

    printf("\n--- Items Sorted by Value/Weight Ratio (Descending) ---\n");
    printf("%-6s %-10s %-10s %-12s\n", "Item", "Weight", "Value", "Ratio");
    printf("%-6s %-10s %-10s %-12s\n", "----", "------", "-----", "-----");
    for (int i = 0; i < n; i++) {
        printf("%-6d %-10.2f %-10.2f %-12.4f\n",
               items[i].id, items[i].weight,
               items[i].value, items[i].ratio);
    }

    /* Step 3: Greedy selection */
    double totalProfit   = 0.0;
    double remainingCap  = capacity;

    printf("\n--- Loading Process ---\n");

    for (int i = 0; i < n && remainingCap > 0; i++) {
        if (items[i].weight <= remainingCap) {
            /* Take the whole item */
            totalProfit  += items[i].value;
            remainingCap -= items[i].weight;
            printf("Item %d: Took FULL item  | Weight: %.2f | Value: %.2f | Remaining Capacity: %.2f\n",
                   items[i].id, items[i].weight, items[i].value, remainingCap);
        } else {
            /* Take a fraction */
            double fraction = remainingCap / items[i].weight;
            double takenVal = fraction * items[i].value;
            totalProfit  += takenVal;
            printf("Item %d: Took %.4f fraction | Weight taken: %.2f | Value gained: %.2f | Remaining Capacity: 0.00\n",
                   items[i].id, fraction,
                   remainingCap, takenVal);
            remainingCap = 0;
        }
    }

    return totalProfit;
}

int main(void) {
    /* -------- INPUT -------- */
    int n;
    printf("=== Cargo Loading Optimizer (Fractional Knapsack) ===\n\n");
    printf("Enter number of cargo items: ");
    scanf("%d", &n);

    Item *items = (Item *)malloc(n * sizeof(Item));
    if (!items) {
        fprintf(stderr, "Memory allocation failed.\n");
        return 1;
    }

    printf("Enter weight and value for each item (format: weight value):\n");
    for (int i = 0; i < n; i++) {
        items[i].id = i + 1;
        printf("  Item %d -> Weight Value: ", i + 1);
        scanf("%lf %lf", &items[i].weight, &items[i].value);
    }

    double capacity;
    printf("Enter truck capacity (max weight): ");
    scanf("%lf", &capacity);

    /* -------- SOLVE -------- */
    double maxProfit = fractionalKnapsack(items, n, capacity);

    /* -------- OUTPUT -------- */
    printf("\n==============================\n");
    printf("  Maximum Profit = %.2f\n", maxProfit);
    printf("==============================\n");

    free(items);
    return 0;
}