#include <stdio.h>

#include "Label.h"

int main(void)
{
    // build the label of a product
    char label[LABEL_SIZE] = "";
    const int length = getLabel(label, LABEL_SIZE, "hammer drill", 12);
    printf("%s\n", label);

    // no room for the whole label and '\0'
    if (length >= LABEL_SIZE) {
        fprintf(stderr, "Cut off, the length is %d.\n", length);
        return 1;
    }
    return 0;
}
