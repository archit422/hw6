#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>
#include <cctype>

typedef std::size_t HASH_INDEX_T;

struct MyStringHash {
    HASH_INDEX_T rValues[5] { 983132572, 1468777056, 552714139, 984953261, 261934300 };
    MyStringHash(bool debug = true)
    {
        if(false == debug){
            generateRValues();
        }
    }
    // hash function entry point (i.e. this is h(k))
    HASH_INDEX_T operator()(const std::string& k) const
    {
        // Add your code here

        unsigned long long w[5] = {0,0,0,0,0};

        int index = 4;
        int position = static_cast<int>(k.size()) -1; 

        while(position >= 0 && index >= 0)
        {
            unsigned long long val_chunk = 0;
            unsigned long long power = 1;

            for(int i =0;i<6 && position >=0; ++i, --position)
            {
              HASH_INDEX_T num_val = letterDigitToNumber(k[position]);
              val_chunk += static_cast<unsigned long long>(num_val) * power; 
              power *= 36;  
            }
            w[index] = val_chunk;
            --index;
        }

        unsigned long long h = 0;

        for(int i = 0;i<5;++i)
        {
            h+= static_cast<unsigned long long>(rValues[i] * w[i]);
        }

        return static_cast<HASH_INDEX_T>(h);
    }

    // A likely helper function is to convert a-z,0-9 to an integral value 0-35
    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
        // Add code here or delete this helper function if you do not want it
        if(std::isalpha(static_cast<unsigned char>(letter)))
        {
            letter = static_cast<char> (std::tolower(static_cast<unsigned char>(letter)));

            
        }
        
        if(letter >= 'a' && letter <='z')
            {
                return static_cast<HASH_INDEX_T>(letter - 'a');
            }
        else if(letter>= '0' && letter <= '9')
            {
                return static_cast<HASH_INDEX_T>(26+(letter - '0'));
            }
        else
            {
                return 0;
            }
    }

    // Code to generate the random R values
    void generateRValues()
    {
        // obtain a seed from the system clock:
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 generator (seed);  // mt19937 is a standard random number generator

        // Simply call generator() [it has an operator()] to get another random number
        for(int i{ 0 }; i < 5; ++i)
        {
            rValues[i] = generator();
        }
    }
};

#endif
