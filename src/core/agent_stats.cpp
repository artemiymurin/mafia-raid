#include "agent_stats.h"
#include <godot_cpp/core/class_db.hpp>

namespace godot {

void AgentStats::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_max_hp", "value"), &AgentStats::set_max_hp);
    ClassDB::bind_method(D_METHOD("get_max_hp"), &AgentStats::get_max_hp);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "max_hp", PROPERTY_HINT_RANGE, "1,1000,1"), "set_max_hp", "get_max_hp");

    ClassDB::bind_method(D_METHOD("set_max_ammo", "value"), &AgentStats::set_max_ammo);
    ClassDB::bind_method(D_METHOD("get_max_ammo"), &AgentStats::get_max_ammo);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "max_ammo", PROPERTY_HINT_RANGE, "1,500,1"), "set_max_ammo", "get_max_ammo");

    ClassDB::bind_method(D_METHOD("set_max_stamina", "value"), &AgentStats::set_max_stamina);
    ClassDB::bind_method(D_METHOD("get_max_stamina"), &AgentStats::get_max_stamina);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "max_stamina", PROPERTY_HINT_RANGE, "1.0,500.0,1.0"), "set_max_stamina", "get_max_stamina");

    ClassDB::bind_method(D_METHOD("set_flashlight_capacity", "value"), &AgentStats::set_flashlight_capacity);
    ClassDB::bind_method(D_METHOD("get_flashlight_capacity"), &AgentStats::get_flashlight_capacity);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "flashlight_capacity", PROPERTY_HINT_RANGE, "1.0,500.0,1.0"), "set_flashlight_capacity", "get_flashlight_capacity");
}

void AgentStats::set_max_hp(int p_value) {
    max_hp = p_value < 1 ? 1 : p_value;
}

int AgentStats::get_max_hp() const {
    return max_hp;
}

void AgentStats::set_max_ammo(int p_value) {
    max_ammo = p_value < 1 ? 1 : p_value;
}

int AgentStats::get_max_ammo() const {
    return max_ammo;
}

void AgentStats::set_max_stamina(float p_value) {
    max_stamina = p_value < 1.0f ? 1.0f : p_value;
}

float AgentStats::get_max_stamina() const {
    return max_stamina;
}

void AgentStats::set_flashlight_capacity(float p_value) {
    flashlight_capacity = p_value < 1.0f ? 1.0f : p_value;
}

float AgentStats::get_flashlight_capacity() const {
    return flashlight_capacity;
}

} // namespace godot