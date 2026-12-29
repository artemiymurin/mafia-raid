#ifndef AGENT_CONTROLLER_H
#define AGENT_CONTROLLER_H

#include <godot_cpp/classes/character_body3d.hpp>
#include <godot_cpp/variant/vector3.hpp>
#include "agent_stats.h"

namespace godot {

class AgentController : public CharacterBody3D {
    GDCLASS(AgentController, CharacterBody3D)

private:
    Ref<AgentStats> stats;

    // Параметры движения (можно настраивать в инспекторе)
    float move_speed = 6.0f;
    float sprint_multiplier = 1.6f;

    // Параметры стамины
    float max_stamina = 100.0f;
    float current_stamina = 100.0f;
    float stamina_drain_rate = 28.0f;
    float stamina_regen_rate = 20.0f;
    float stamina_regen_delay = 0.8f;
    float stamina_regen_timer = 0.0f;

    // Параметры переката (Dodge Roll)
    float dodge_speed = 14.0f;
    float dodge_duration = 0.25f;
    float dodge_cooldown = 0.6f;
    float dodge_stamina_cost = 30.0f;

    // Текущее состояние
    bool is_dodging = false;
    bool is_invulnerable = false;
    float dodge_timer = 0.0f;
    float dodge_cooldown_timer = 0.0f;
    Vector3 dodge_direction = Vector3(0.0f, 0.0f, -1.0f);
    Vector3 last_move_direction = Vector3(0.0f, 0.0f, -1.0f);

    void start_dodge(const Vector3 &direction);
    void update_stamina(float delta, bool is_sprinting);

protected:
    static void _bind_methods();

public:
    AgentController() = default;
    ~AgentController() override = default;

    void _ready() override;
    void _physics_process(double delta) override;

    // Геттеры и сеттеры для Inspector
    void set_stats(const Ref<AgentStats> &p_stats);
    Ref<AgentStats> get_stats() const;

    void set_move_speed(float p_speed);
    float get_move_speed() const;

    void set_sprint_multiplier(float p_mult);
    float get_sprint_multiplier() const;

    void set_max_stamina(float p_max);
    float get_max_stamina() const;

    float get_current_stamina() const;
    bool get_is_dodging() const;
    bool get_is_invulnerable() const;
};

} // namespace godot

#endif // AGENT_CONTROLLER_H