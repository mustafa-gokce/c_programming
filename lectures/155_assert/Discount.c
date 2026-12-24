#include "Discount.h"

#include <assert.h>

int getReducedPrice(const int price, const int percent)
{
    // percent must be in its range, else the caller has a mistake
    assert(percent >= 0 && percent <= PERCENT_OF_ALL);

    // expose the price without the discount
    return price - price * percent / PERCENT_OF_ALL;
}
