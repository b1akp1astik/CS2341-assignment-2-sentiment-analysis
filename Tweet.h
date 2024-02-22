#ifndef TWEET_H
#define TWEET_H

#include "DSString.h"
#include <vector>

class Tweet
{

private: // contains full tweet data sentiment,id,Date,Query,User,Tweet
    DSString tweetData;
    DSString sentiment;          // tweets sentiment
    DSString id;                 // tweets id
    DSString date;               // tweets Date
    DSString query;              // tweets Query
    DSString user;               // tweets User
    DSString theTweet;           // the tweet
    std::vector<DSString> words; // vector of words

public:
    // constructors and functions

    Tweet();         // default constructor
    Tweet(DSString); // constructor that takes a DSString
    // operator overrides
    bool operator==(const Tweet &) const;
    bool operator!=(const Tweet &) const;
    bool operator<(const Tweet &) const;
    // setters
    void setTweetData(DSString);
    void setSentiment(DSString);
    // getters
    DSString getSentiment() const;
    bool isGood() const;
    DSString getID() const;
    DSString getTheTweet() const;
    DSString getWordAt(size_t) const;
    size_t getWordCount() const;
    // tokenizer and parser for organizing data
    void tokenizeTweet(DSString);
    // word tokenize function
    void tokenizeWords();

    // big 3? copy constructor, destructor, = assignment operator
    //  you can also implement the move versions for the big 5 (C+11)
};

#endif