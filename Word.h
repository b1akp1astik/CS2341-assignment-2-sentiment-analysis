#ifndef WORD_H
#define WORD_H

#include "DSString.h"

class Word
{

private:
    DSString theWord;      // a DSString containing word
    size_t count;          // times word appeared
    int sentiment;         // determined sentiment
    size_t goodTweets = 0; // amount of good tweets word appears
    size_t badTweets = 0;  // amount of bad tweets word appears

public:
    // default constructor
    Word();
    // DSString passed constructor
    Word(DSString);
    // prefix operator ++ overwrite
    Word &operator++();
    // postfix operator ++ overwrite
    Word operator++(int);
    // == operator overide for word compare
    bool operator==(const Word &) const;
    // == operator overide for dsstring compare
    bool operator==(const DSString &) const;
    // != operator overide for dsstring compare
    bool operator!=(const Word &) const;
    // != operator overide for DSString compare
    bool operator!=(const DSString &) const;
    // < operator overide for word compare
    bool operator<(const Word &) const;
    // < operator overide for DSString compare
    bool operator<(const DSString &) const;
    // sentiment setter
    void setSentimentAs(int);
    // function that determines sentiment from good and bad tweet appearances
    void setSentiment();
    // add to good count
    void plusGood();
    // add to bad count
    void plusBad();
    // return count
    size_t getCount() const;
    // return word
    DSString getWord() const;
    // return good count
    size_t getGood() const;
    // return bad count
    size_t getBad() const;
    // return sentiment
    int getSentiment() const;
    // print function
    void print() const;
};

#endif