extends Node3D

@export var camera: Camera3D

func _process(_delta: float) -> void:
	if camera == null:
		return

	var mouse_pos := get_viewport().get_mouse_position()
	var ray_origin := camera.project_ray_origin(mouse_pos)
	var ray_dir := camera.project_ray_normal(mouse_pos)

	# Пересекаем луч из ортографической камеры с горизонтальной плоскостью фонарика (Y = global_position.y)
	var aim_plane := Plane(Vector3.UP, global_position.y)
	var hit_point = aim_plane.intersects_ray(ray_origin, ray_dir)

	if hit_point != null:
		var target := Vector3(hit_point.x, global_position.y, hit_point.z)
		if global_position.distance_squared_to(target) > 0.001:
			look_at(target, Vector3.UP)
