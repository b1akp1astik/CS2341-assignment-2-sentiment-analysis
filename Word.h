#ifndef WORD_H
#define WORD_H

#include "DSString.h"

class Word
{

private:
    DSString theWord; //a DSString containing word
    size_t count;//times word appeared
    size_t sentiment; //determined sentiment

public:

//constructors and functions
Word();

Word(DSString);

void updateCount();

void setLowerCase();

size_t getCount() const;

DSString getWord() const;

};

#endif