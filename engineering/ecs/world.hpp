#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
namespace cf {
struct Entity { std::size_t index; std::uint64_t generation; };
struct Position { double x, y; };
struct Velocity { double x, y; };
template<std::size_t N> class World {
    struct Slot {
        std::uint64_t generation = 1;
        bool alive = false;
        std::optional<Position> position;
        std::optional<Velocity> velocity;
    };
    std::array<Slot,N> slots{};
    Slot* find(Entity id) {
        if(id.index >= N) return nullptr;
        auto& s = slots[id.index];
        return s.alive && s.generation == id.generation ? &s : nullptr;
    }
public:
    std::optional<Entity> create() {
        for(std::size_t i=0;i<N;++i) {
            auto& s=slots[i];
            if(!s.alive && s.generation != 0) {
                s.alive=true;
                return Entity{i,s.generation};
            }
        }
        return std::nullopt;
    }
    bool destroy(Entity id) {
        auto* s=find(id);
        if(!s) return false;
        s->alive=false; s->position.reset(); s->velocity.reset();
        s->generation = s->generation == std::numeric_limits<std::uint64_t>::max() ? 0 : s->generation+1;
        return true;
    }
    bool set(Entity id, Position v) {
        if(auto* s=find(id)) { s->position=v; return true; }
        return false;
    }
    bool set(Entity id, Velocity v) {
        if(auto* s=find(id)) { s->velocity=v; return true; }
        return false;
    }
    std::optional<Position> position(Entity id) {
        auto* s=find(id);
        return s ? s->position : std::nullopt;
    }
    void step(double dt) {
        for(auto& s:slots) if(s.alive && s.position && s.velocity) {
            s.position->x += s.velocity->x*dt;
            s.position->y += s.velocity->y*dt;
        }
    }
};
}
