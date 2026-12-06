#pragma once

class Score {
public:
    void add(int points);
    int total() const;
    void reset();

private:
    int points = 0;
};
