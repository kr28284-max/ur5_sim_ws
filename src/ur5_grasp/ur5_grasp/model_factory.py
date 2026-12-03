"""Build simple SDF models whose dimensions come from ROS parameters."""

from __future__ import annotations

import math
from typing import Sequence


def _inertial(mass: float, ixx: float, iyy: float, izz: float) -> str:
    return f'''<inertial><mass>{mass:.9g}</mass><inertia>
      <ixx>{ixx:.9g}</ixx><ixy>0</ixy><ixz>0</ixz>
      <iyy>{iyy:.9g}</iyy><iyz>0</iyz><izz>{izz:.9g}</izz>
    </inertia></inertial>'''


def _box_inertia(mass: float, size: Sequence[float]):
    x, y, z = size
    return (
        mass * (y * y + z * z) / 12.0,
        mass * (x * x + z * z) / 12.0,
        mass * (x * x + y * y) / 12.0,
    )


def table_sdf(name: str, size: Sequence[float], color: Sequence[float]) -> str:
    sx, sy, sz = size
    rgba = ' '.join(str(float(value)) for value in color)
    return f'''<?xml version="1.0"?>
<sdf version="1.6"><model name="{name}"><static>true</static><link name="link">
  <collision name="collision"><geometry><box><size>{sx} {sy} {sz}</size></box></geometry>
    <surface><friction><ode><mu>1.0</mu><mu2>1.0</mu2></ode></friction></surface>
  </collision>
  <visual name="visual"><geometry><box><size>{sx} {sy} {sz}</size></box></geometry>
    <material><ambient>{rgba}</ambient><diffuse>{rgba}</diffuse></material>
  </visual>
</link></model></sdf>'''


def duplo_sdf(name: str, size: Sequence[float], mass: float, color: Sequence[float]) -> str:
    sx, sy, sz = size
    ixx, iyy, izz = _box_inertia(mass, size)
    rgba = ' '.join(str(float(value)) for value in color)
    return f'''<?xml version="1.0"?>
<sdf version="1.6"><model name="{name}"><static>false</static><link name="link"><gravity>0</gravity>
  {_inertial(mass, ixx, iyy, izz)}
  <collision name="body_collision"><geometry><box><size>{sx} {sy} {sz}</size></box></geometry>
    <surface><friction><ode><mu>1.0</mu><mu2>1.0</mu2></ode></friction></surface>
  </collision>
  <visual name="body_visual"><geometry><box><size>{sx} {sy} {sz}</size></box></geometry>
    <material><ambient>{rgba}</ambient><diffuse>{rgba}</diffuse></material>
  </visual>
</link></model></sdf>'''


def hammer_sdf(
    name: str,
    length: float,
    handle_diameter: float,
    head_width: float,
    head_thickness: float,
    head_height: float,
    mass: float,
) -> str:
    handle_length = length - head_thickness
    if handle_length <= 0.0:
        raise ValueError('hammer length must exceed head thickness')
    handle_x = -0.5 * head_thickness
    head_x = 0.5 * (length - head_thickness)
    handle_mass = mass * 0.35
    head_mass = mass - handle_mass
    radius = handle_diameter * 0.5
    # Cylinder inertia is rotated from its native Z axis to local X.
    handle_ixx = 0.5 * handle_mass * radius * radius
    handle_iyy = handle_mass * (3.0 * radius * radius + handle_length * handle_length) / 12.0
    hx, hy, hz = _box_inertia(head_mass, (head_thickness, head_width, head_height))
    return f'''<?xml version="1.0"?>
<sdf version="1.6"><model name="{name}"><static>false</static>
  <link name="link"><gravity>false</gravity>
    {_inertial(mass, handle_ixx + hx, handle_iyy + hy, handle_iyy + hz)}
    <collision name="handle_collision"><pose>{handle_x} 0 0 0 {math.pi / 2.0} 0</pose>
      <geometry><cylinder><radius>{radius}</radius><length>{handle_length}</length></cylinder></geometry>
      <surface><friction><ode><mu>1.0</mu><mu2>1.0</mu2></ode></friction></surface>
    </collision>
    <visual name="handle_visual"><pose>{handle_x} 0 0 0 {math.pi / 2.0} 0</pose>
      <geometry><cylinder><radius>{radius}</radius><length>{handle_length}</length></cylinder></geometry>
      <material><ambient>0.38 0.20 0.08 1</ambient><diffuse>0.50 0.28 0.10 1</diffuse></material>
    </visual>
    <collision name="head_collision"><pose>{head_x} 0 0 0 0 0</pose>
      <geometry><box><size>{head_thickness} {head_width} {head_height}</size></box></geometry>
      <surface><friction><ode><mu>1.0</mu><mu2>1.0</mu2></ode></friction></surface>
    </collision>
    <visual name="head_visual"><pose>{head_x} 0 0 0 0 0</pose>
      <geometry><box><size>{head_thickness} {head_width} {head_height}</size></box></geometry>
      <material><ambient>0.18 0.18 0.20 1</ambient><diffuse>0.32 0.32 0.35 1</diffuse></material>
    </visual>
  </link>
</model></sdf>'''
