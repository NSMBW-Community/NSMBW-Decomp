#pragma once

class dGameDisplay_c {
public:
    void setPlayNum(int *);
    void setCoinNum(int);
    void setScore(int);
    void setCollect();

    static const int c_PLAYNUM_DIGIT;
};
