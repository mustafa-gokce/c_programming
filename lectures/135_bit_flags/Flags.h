#ifndef FLAGS_FLAGS_H
#define FLAGS_FLAGS_H

/*
 * One bit for each style of a text.
 */
enum FlagType {
    FLAG_BOLD = 0x01,       // thick letters
    FLAG_ITALIC = 0x02,     // sloping letters
    FLAG_UNDERLINED = 0x04, // a line below the letters
};

#endif // FLAGS_FLAGS_H
