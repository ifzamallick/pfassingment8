#include <stdio.h>

int main(void) {
    double costPrice, sellPrice, quantity;
    double *pCost = &costPrice;
    double *pSell = &sellPrice;
    double *pQty = &quantity;

    printf("Enter cost price: ");
    scanf("%lf", pCost);

    printf("Enter selling price: ");
    scanf("%lf", pSell);

    printf("Enter quantity sold: ");
    scanf("%lf", pQty);

    double totalCost, totalSales, diff;
    double *pTotalCost = &totalCost;
    double *pTotalSales = &totalSales;
    double *pDiff = &diff;

    *pTotalCost = (*pCost) * (*pQty);
    *pTotalSales = (*pSell) * (*pQty);
    *pDiff = (*pTotalSales) - (*pTotalCost);

    printf("\nTotal Cost  : Rs. %.2f\n", *pTotalCost);
    printf("Total Sales : Rs. %.2f\n", *pTotalSales);

    if (*pDiff > 0) {
        printf("Result      : Profit (Rs. %.2f)\n", *pDiff);
    } else if (*pDiff < 0) {
        printf("Result      : Loss (Rs. %.2f)\n", -(*pDiff));
    } else {
        printf("Result      : No profit no loss\n");
    }

    double profitPercent = 0.0;
    double *pProfitPercent = &profitPercent;

    if (*pTotalCost > 0) {
        *pProfitPercent = ((*pDiff) / (*pTotalCost)) * 100.0;
    }
    printf("Profit %%    : %.2f%%\n", *pProfitPercent);

    double *pLarger = NULL;
    if (*pCost > *pSell) {
        pLarger = pCost;
        printf("Larger price points to costPrice: Rs. %.2f\n", *pLarger);
    } else if (*pSell > *pCost) {
        pLarger = pSell;
        printf("Larger price points to sellPrice: Rs. %.2f\n", *pLarger);
    } else {
        pLarger = pCost;
        printf("Both prices are equal, pointing to costPrice: Rs. %.2f\n", *pLarger);
    }

    printf("\n--- ADDRESS TABLE ---\n");
    printf("%-15s %-20s\n", "Name", "Address");
    printf("%-15s %p\n", "costPrice", (void *)&costPrice);
    printf("%-15s %p\n", "sellPrice", (void *)&sellPrice);
    printf("%-15s %p\n", "quantity", (void *)&quantity);
    printf("%-15s %p\n", "pCost", (void *)&pCost);
    printf("%-15s %p\n", "pSell", (void *)&pSell);
    printf("%-15s %p\n", "pQty", (void *)&pQty);
    printf("%-15s %p\n", "pLarger", (void *)&pLarger);

    return 0;
}