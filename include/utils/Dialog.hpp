#pragma once
#include <queue>
#include <string>

class Dialog
{
public:
    Dialog()
    {
        messages_ = {};
    }
    void push(const std::string &msg)
    {
        messages_.push(msg);
    }

    bool empty() const
    {
        return messages_.empty();
    }

    const std::string &front() const
    {
        return messages_.front();
    }

    std::string pop()
    {
        auto msg = messages_.front();
        messages_.pop();
        return msg;
    }

    void clear()
    {
        while (!messages_.empty())
            messages_.pop();
    }

private:
    std::queue<std::string> messages_;
};
