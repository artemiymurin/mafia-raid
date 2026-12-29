#include "agent_controller.h"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void AgentController::_bind_methods() {
    // Ресурс характеристик
    ClassDB::bind_method(D_METHOD("set_stats", "stats"), &AgentController::set_stats);
    ClassDB::bind_method(D_METHOD("get_stats"), &AgentController::get_stats);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "stats", PROPERTY_HINT_RESOURCE_TYPE, "AgentStats"), "set_stats", "get_stats");

    // Движение
    ClassDB::bind_method(D_METHOD("set_move_speed", "speed"), &AgentController::set_move_speed);
    ClassDB::bind_method(D_METHOD("get_move_speed"), &AgentController::get_move_speed);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "move_speed", PROPERTY_HINT_RANGE, "1.0,20.0,0.5"), "set_move_speed", "get_move_speed");

    ClassDB::bind_method(D_METHOD("set_sprint_multiplier", "mult"), &AgentController::set_sprint_multiplier);
    ClassDB::bind_method(D_METHOD("get_sprint_multiplier"), &AgentController::get_sprint_multiplier);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "sprint_multiplier", PROPERTY_HINT_RANGE, "1.0,3.0,0.1"), "set_sprint_multiplier", "get_sprint_multiplier");

    // Стамина и состояния
    ClassDB::bind_method(D_METHOD("set_max_stamina", "max_stamina"), &AgentController::set_max_stamina);
    ClassDB::bind_method(D_METHOD("get_max_stamina"), &AgentController::get_max_stamina);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "max_stamina", PROPERTY_HINT_RANGE, "10.0,500.0,5.0"), "set_max_stamina", "get_max_stamina");

    ClassDB::bind_method(D_METHOD("get_current_stamina"), &AgentController::get_current_stamina);
    ClassDB::bind_method(D_METHOD("get_is_dodging"), &AgentController::get_is_dodging);
    ClassDB::bind_method(D_METHOD("get_is_invulnerable"), &AgentController::get_is_invulnerable);

    // Сигналы для UI и анимаций
    ADD_SIGNAL(MethodInfo("stamina_changed",
        PropertyInfo(Variant::FLOAT, "current"),
        PropertyInfo(Variant::FLOAT, "max_value")));
    ADD_SIGNAL(MethodInfo("dodge_started", PropertyInfo(Variant::VECTOR3, "direction")));
    ADD_SIGNAL(MethodInfo("dodge_finished"));
}

void AgentController::_ready() {
    current_stamina = max_stamina;
    emit_signal("stamina_changed", current_stamina, max_stamina);
}

void AgentController::_physics_process(double delta) {
    // Не выполняем игровую логику внутри редактора Godot
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    float dt = static_cast<float>(delta);
    Input *input = Input::get_singleton();

    if (dodge_cooldown_timer > 0.0f) {
        dodge_cooldown_timer -= dt;
    }

    // 1. Читаем ввод WASD (в 2.5D: -Z вверх/север, +Z вниз/юг)
    Vector2 input_vec = input->get_vector("move_left", "move_right", "move_up", "move_down");
    Vector3 move_dir = Vector3(input_vec.x, 0.0f, input_vec.y);
    if (move_dir.length_squared() > 0.001f) {
        move_dir.normalize();
        last_move_direction = move_dir;
    }

    // 2. Проверяем запуск переката
    if (!is_dodging && dodge_cooldown_timer <= 0.0f && input->is_action_just_pressed("dodge")) {
        if (current_stamina >= dodge_stamina_cost) {
            Vector3 roll_dir = (move_dir.length_squared() > 0.001f) ? move_dir : last_move_direction;
            start_dodge(roll_dir);
        }
    }

    Vector3 vel = get_velocity();
    bool is_sprinting = false;

    // 3. Считаем скорость
    if (is_dodging) {
        dodge_timer -= dt;
        vel.x = dodge_direction.x * dodge_speed;
        vel.z = dodge_direction.z * dodge_speed;

        if (dodge_timer <= 0.0f) {
            is_dodging = false;
            is_invulnerable = false;
            emit_signal("dodge_finished");
        }
    } else {
        bool wants_sprint = input->is_action_pressed("sprint") && move_dir.length_squared() > 0.001f;
        if (wants_sprint && current_stamina > 1.0f) {
            is_sprinting = true;
        }

        float current_speed = is_sprinting ? (move_speed * sprint_multiplier) : move_speed;
        vel.x = move_dir.x * current_speed;
        vel.z = move_dir.z * current_speed;
    }

    // Прижимаем агента к полу
    if (!is_on_floor()) {
        vel.y -= 20.0f * dt;
    } else {
        vel.y = 0.0f;
    }

    update_stamina(dt, is_sprinting);
    set_velocity(vel);
    move_and_slide();
}

void AgentController::start_dodge(const Vector3 &direction) {
    is_dodging = true;
    is_invulnerable = true;
    dodge_timer = dodge_duration;
    dodge_cooldown_timer = dodge_cooldown;
    dodge_direction = direction;

    current_stamina = UtilityFunctions::max(0.0f, current_stamina - dodge_stamina_cost);
    stamina_regen_timer = stamina_regen_delay;
    emit_signal("stamina_changed", current_stamina, max_stamina);
    emit_signal("dodge_started", dodge_direction);
}

void AgentController::update_stamina(float delta, bool is_sprinting) {
    float prev_stamina = current_stamina;

    if (is_sprinting) {
        current_stamina = UtilityFunctions::max(0.0f, current_stamina - stamina_drain_rate * delta);
        stamina_regen_timer = stamina_regen_delay;
    } else if (!is_dodging) {
        if (stamina_regen_timer > 0.0f) {
            stamina_regen_timer -= delta;
        } else if (current_stamina < max_stamina) {
            current_stamina = UtilityFunctions::min(max_stamina, current_stamina + stamina_regen_rate * delta);
        }
    }

    if (prev_stamina != current_stamina) {
        emit_signal("stamina_changed", current_stamina, max_stamina);
    }
}

void AgentController::set_stats(const Ref<AgentStats> &p_stats) { stats = p_stats; }
Ref<AgentStats> AgentController::get_stats() const { return stats; }

void AgentController::set_move_speed(float p_speed) { move_speed = p_speed; }
float AgentController::get_move_speed() const { return move_speed; }

void AgentController::set_sprint_multiplier(float p_mult) { sprint_multiplier = p_mult; }
float AgentController::get_sprint_multiplier() const { return sprint_multiplier; }

void AgentController::set_max_stamina(float p_max) {
    max_stamina = p_max;
    current_stamina = UtilityFunctions::min(current_stamina, max_stamina);
}
float AgentController::get_max_stamina() const { return max_stamina; }

float AgentController::get_current_stamina() const { return current_stamina; }
bool AgentController::get_is_dodging() const { return is_dodging; }
bool AgentController::get_is_invulnerable() const { return is_invulnerable; }