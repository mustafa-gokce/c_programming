#include <stdio.h>

int main(void)
{
    // the fence, in metres
    const int length = 10;
    const int distance = 2;

    // set a post at 0 m, then every 2 m
    int postCount = 0;
    for (int place = 0; place <= length; place = place + distance) {
        printf("post at %d m\n", place);
        ++postCount;
    }

    // all posts, also the one at the end
    printf("%d posts\n", postCount);
    return 0;
}
