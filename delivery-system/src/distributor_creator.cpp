#include "distributor_creator.h"
#include "first_free_distributor.h"
#include "heavy_first_distributor.h"

std::unique_ptr<OrderDistributor> FirstFreeCreator::create() const {
    return std::make_unique<FirstFreeDistributor>();
}

std::unique_ptr<OrderDistributor> HeavyFirstCreator::create() const {
    return std::make_unique<HeavyFirstDistributor>();
}
