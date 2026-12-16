#include "../engineering/ecs/world.hpp"
#define CHECK(v) do { if(!(v)) return __LINE__; } while(0)
int main() {
    cf::World<2> world;
    auto a=world.create(), b=world.create();
    CHECK(a && b && !world.create());
    CHECK(world.set(*a,cf::Position{1,2}));
    CHECK(world.set(*a,cf::Velocity{2,4}));
    CHECK(world.set(*b,cf::Position{8,9}));
    world.step(0.5);
    CHECK(world.position(*a)->x==2 && world.position(*a)->y==4);
    CHECK(world.position(*b)->x==8);
    CHECK(world.destroy(*a) && !world.destroy(*a));
    auto c=world.create();
    CHECK(c && c->index==a->index && c->generation!=a->generation);
    CHECK(!world.position(*a) && !world.set(*a,cf::Velocity{1,1}));
    CHECK(!world.position(*c));
    CHECK(!world.destroy(cf::Entity{99,1}));
    return 0;
}
