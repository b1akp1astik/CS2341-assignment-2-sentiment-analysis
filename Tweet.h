#ifndef TWEET_H
#define TWEET_H

#include "DSString.h"
#include <vector>
#include "porter2_stemmer.h"

class Tweet
{

private:                         // contains full tweet data sentiment,id,Date,Query,User,Tweet
    DSString tweetData;          // entire text of tweet data
    DSString sentiment;          // tweets sentiment
    DSString id;                 // tweets id
    DSString date;               // tweets Date
    DSString query;              // tweets Query
    DSString user;               // tweets User
    DSString theTweet;           // the actual tweet itself
    std::vector<DSString> words; // vector of words

public:
    // constructors and functions

    Tweet();         // default constructor
    Tweet(DSString); // constructor that takes a DSString
    // operator overrides
    // == operator overide
    bool operator==(const Tweet &) const;
    // != operator overide
    bool operator!=(const Tweet &) const;
    // < operator overide
    bool operator<(const Tweet &) const;
    // setters
    // sets tweet data variable
    void setTweetData(DSString);
    // set tweet sentiment
    void setSentiment(DSString);
    // getters
    // return sentiment
    DSString getSentiment() const;
    // checks if tweet is good sentiment
    bool isGood() const;
    // return id
    DSString getID() const;
    // returns the tweet text
    DSString getTheTweet() const;
    // returns word from word vector at passed index
    DSString getWordAt(size_t);
    // returns size of word vector
    size_t getWordCount() const;
    // tokenizer and parser for organizing data
    void tokenizeTweet(DSString);
    // word tokenize function, O(n*m) complexity
    void tokenizeWords();
};

#endif