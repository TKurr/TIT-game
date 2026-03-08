#pragma once

#include <random>
#include "Units/Unit.hpp"
#include "Exception.hpp"

namespace Random{
    // static engine
    inline std::mt19937& engine() {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        return gen;
    }

    // output integer
    inline int RandomRange(int min, int max) {
        std::uniform_int_distribution<int> dist(min, max);
        return dist(engine());
    }

    // output any type
    template<typename T>
    inline T RandomVector(const std::vector<T>& vec) {
        try{
            if(vec.empty())
            {
                throw VectorEmptyException();
            }
        }
        catch(VectorEmptyException e){
            std::cout<<e.what()<<std::endl;
            return T();
        }
        int index = RandomRange(0, static_cast<int>(vec.size()) - 1);
        return vec[index];
    }

    // output boolean
    inline bool RandomBool(float probability) {
        std::uniform_real_distribution<float> dist(0.0f, 1.0f);
        return (dist(engine()) < probability);
    }

    //output  Chance Value
    inline bool RandomChanceValue(float probability) {
        std::uniform_real_distribution<float> dist(0.0f, 1.0f);
        return dist(engine());
    }
}