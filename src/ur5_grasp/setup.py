import os
from glob import glob

from setuptools import find_packages, setup


package_name = 'ur5_grasp'
model_files = [path for path in glob('models/**/*', recursive=True) if os.path.isfile(path)]
model_data = {}
for path in model_files:
    destination = os.path.join('share', package_name, os.path.dirname(path))
    model_data.setdefault(destination, []).append(path)

setup(
    name=package_name,
    version='0.1.0',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages', ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
        ('share/' + package_name, ['README.md']),
        ('share/' + package_name + '/config', glob('config/*.yaml')),
        ('share/' + package_name + '/launch', glob('launch/*.launch.py')),
    ] + list(model_data.items()),
    install_requires=['setuptools'],
    tests_require=['pytest'],
    zip_safe=True,
    maintainer='grasp_ws maintainer',
    maintainer_email='maintainer@example.com',
    description='UR5e simulation table and object support',
    license='Apache-2.0',
    entry_points={'console_scripts': [
        'object_spawn_node = ur5_grasp.object_spawn_node:main',
        'planning_scene_node = ur5_grasp.planning_scene_node:main',
        'ur5_executor_node = ur5_grasp.ur5_executor_node:main',
        'manual_pick_node = ur5_grasp.manual_pick_node:main',
        'vision_candidate_node = ur5_grasp.vision_candidate_node:main',
        'domain_bridge_node = ur5_grasp.domain_bridge_node:main',
        'offline_omx_node = ur5_grasp.offline_omx_node:main',
    ]},
)
