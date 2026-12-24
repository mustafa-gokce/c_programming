#ifndef ASSERTIONS_DISCOUNT_H
#define ASSERTIONS_DISCOUNT_H

#define PERCENT_OF_ALL 100 // the whole price in percent

/*
 * Get the price in cents after a discount.
 * The caller makes sure that percent is a number from 0 to 100.
 */
int getReducedPrice(int price, int percent);

#endif // ASSERTIONS_DISCOUNT_H
