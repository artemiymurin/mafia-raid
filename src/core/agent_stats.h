#ifndef MAFIA_RAID_AGENT_STATS_H
#define MAFIA_RAID_AGENT_STATS_H

#include <godot_cpp/classes/resource.hpp>

namespace godot {

class AgentStats : public Resource {
    GDCLASS(AgentStats, Resource)

private:
    int max_hp = 100;
    int max_ammo = 12;
    float max_stamina = 100.0f;
    float flashlight_capacity = 100.0f;

protected:
    static void _bind_methods();

public:
    AgentStats() = default;
    ~AgentStats() override = default;

    void set_max_hp(int p_value);
    int get_max_hp() const;

    void set_max_ammo(int p_value);
    int get_max_ammo() const;

    void set_max_stamina(float p_value);
    float get_max_stamina() const;

    void set_flashlight_capacity(float p_value);
    float get_flashlight_capacity() const;
};

} // namespace godot

#endif // MAFIA_RAID_AGENT_STATS_H