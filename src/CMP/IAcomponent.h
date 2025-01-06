#pragma once

#include "../utils/bt.h"

struct iaComponent {
    bool tieneBT{};

    std::shared_ptr<Sequence> root;
    std::shared_ptr<Selector> selector;
    std::shared_ptr<Sequence> sequence;
    std::shared_ptr<Condition> condition;
    std::shared_ptr<Act> act1;
    std::shared_ptr<Act> act2;
    std::shared_ptr<Act> act3;
};




