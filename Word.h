#ifndef WORD_H
#define WORD_H

#include "DSString.h"

class Word
{

private:
    DSString theWord; // a DSString containing word
    size_t count;     // times word appeared
    int sentiment;    // determined sentiment
    size_t goodTweets = 0;
    size_t badTweets = 0;

public:
    // constructors and functions
    Word();

    Word(DSString);

    // prefix operator ++ overwrite
    Word &operator++();

    // postfix operator ++ overwrite
    Word operator++(int);

    bool operator==(const Word &) const;
    bool operator==(const DSString &) const;
    bool operator!=(const Word &) const;
    bool operator!=(const DSString &) const;
    bool operator<(const Word &) const;
    bool operator<(const DSString &) const;

    void setSentiment(int);

    void setSentiment();

    void plusGood();
    void plusBad();

    size_t getCount() const;

    DSString getWord() const;

    size_t getGood() const;

    size_t getBad() const;

    int getSentiment() const;

    void print() const;
};

#endif