#ifndef CIPHER_CIPHER_H
#define CIPHER_CIPHER_H

#define SHIFT 3         // how far encrypting moves a letter
#define LETTER_COUNT 26 // from A to Z

/*
 * Move every letter of a string forward in the alphabet, and go on at A after Z.
 * The shift is not negative, all other characters stay as they are.
 */
void shiftText(char text[], int shift);

#endif // CIPHER_CIPHER_H
