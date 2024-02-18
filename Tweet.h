#ifndef TWEET_H
#define TWEET_H

#include "DSString.h"

class Tweet
{

private: //contains full tweet data sentiment,id,Date,Query,User,Tweet
    DSString sentiment;//tweets sentiment
    DSString id;//tweets id
    DSString date;//tweets Date
    DSString query;//tweets Query
    DSString user;//tweets User
    DSString theTweet;//the tweet

public:

//constructors and functions

    Tweet();
    Tweet(DSString); // constructor that takes a DSString
    DSString tweetParser(DSString,size_t);

    //big 3? copy constructor, destructor, = assignment operator
    // you can also implement the move versions for the big 5 (C+11)

    //getters/setters

};

#endif