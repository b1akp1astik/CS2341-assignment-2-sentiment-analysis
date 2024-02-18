#include "Word.h"

//constructors and functions implemented

Word::Word()
    : theWord{""}, count{0}, sentiment{2}
{
}

Word::Word(DSString newWord)
    : count{0}, sentiment{2}
{
theWord = newWord;
}

void Word::updateCount(){

}

void Word::setLowerCase(){
    theWord.toLower();
}

size_t Word::getCount() const
{
    return count;
}

DSString Word::getWord() const
{
    return theWord;
}