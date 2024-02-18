#include "Tweet.h"

//instructors and functions implemented

Tweet::Tweet()
    : sentiment{""}, id{""}, date{""}, query{""}, user{""}, theTweet{""}
{
}

Tweet::Tweet(DSString aTweet){

    size_t index;

    sentiment = aTweet.tokenize(',');
    index = sentiment.length();

    if(sentiment=="4"||sentiment=="0")

    aTweet = tweetParser(aTweet,index);
    id = aTweet.tokenize(',');
    index = id.length();

    aTweet = tweetParser(aTweet,index);
    date = aTweet.tokenize(',');
    index = date.length();
    
    aTweet = tweetParser(aTweet,index);
    query = aTweet.tokenize(',');
    index = query.length();

    aTweet = tweetParser(aTweet,index);
    user = aTweet.tokenize(',');
    index = user.length();

    aTweet = tweetParser(aTweet,index);
    theTweet = aTweet.tokenize(',');

}

DSString Tweet::tweetParser(DSString subtwt, size_t index){
    return subtwt.substring(index, subtwt.length())
}