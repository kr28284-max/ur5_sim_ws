# ur5_sim_ws · UR5e 파지 시뮬레이션

Gazebo Classic에서 UR5e와 Robotiq 2F-85로 Duplo 블록과 망치의 파지·이송 경로를 검증합니다. 카메라 없이 예제 파지 후보를 보내거나, [grasp_ws](https://github.com/kr28284-max/grasp_ws)의 실물 라우터가 전달한 후보를 사용할 수 있습니다.

## 1. 설치와 빌드

**Ubuntu 22.04와 [ROS 2 Humble Desktop](https://docs.ros.org/en/humble/Installation/Ubuntu-Install-Debs.html)** 이 설치된 PC에서 새 Bash 터미널을 엽니다. 기본 설치 위치는 `~/ur5_sim_ws`와 `~/grasp_ws`입니다.

```bash
sudo apt update
sudo apt install -y git
cd ~
git clone --recurse-submodules https://github.com/kr28284-max/ur5_sim_ws.git
cd ~/ur5_sim_ws
./scripts/bootstrap_desktop.sh
```

이미 다른 위치에 `grasp_ws`가 있다면 설치 스크립트를 실행하기 전과 이후 새 터미널에서 `export GRASP_WS_DIR=/실제/경로/grasp_ws`를 설정합니다.

[설치 스크립트](scripts/bootstrap_desktop.sh)는 다음 작업을 수행합니다.

| 단계 | 설치 또는 빌드 대상 |
| --- | --- |
| 시스템 의존성 | colcon, rosdep, `ros-humble-gazebo-ros-pkgs`, `ros-humble-gazebo-ros2-control`, `ros-humble-moveit`, `ros-humble-realsense2-camera` |
| 시뮬레이션 소스 | 서브모듈 커밋을 확인하고 [Gazebo 및 제어 설정 패치](patches/ur5e_robotiq85_sim_fixes.patch) 적용 |
| 공통 메시지 | 옆 디렉터리에 `grasp_ws`가 없으면 자동으로 클론하고 `grasp_interfaces` 빌드 |
| 시뮬레이션 패키지 | rosdep으로 나머지 의존성을 설치하고 외부 패키지 7개와 `ur5_grasp` 빌드 |

실물 연동 시에는 [grasp_ws 설치 안내](https://github.com/kr28284-max/grasp_ws#readme)에 따라 비전·제어 패키지도 빌드합니다.

## 2. 설치 확인

시뮬레이션용 터미널마다 [setup_sim.bash](setup_sim.bash)를 적용합니다. 공통 메시지, Gazebo 플러그인 및 모델 경로를 불러오고 `ROS_DOMAIN_ID`를 **44**로 설정합니다.

```bash
cd ~/ur5_sim_ws
source ./setup_sim.bash
echo "$ROS_DOMAIN_ID"
ros2 pkg prefix grasp_interfaces
ros2 pkg prefix ur5_grasp
colcon test --packages-select ur5_grasp
colcon test-result --verbose
```

도메인 번호가 44이고 두 패키지의 설치 경로가 출력되는지 확인합니다. `grasp_interfaces`를 찾지 못하면 `GRASP_WS_DIR`가 가리키는 워크스페이스와 그 안의 `install/grasp_interfaces`를 확인합니다.

## 3. 실물 장비 없이 Duplo 파지 계획 확인

**터미널 1**에서 Gazebo와 MoveIt을 시작합니다. 기본값인 `execution_enabled:=false`에서는 경로 계획 결과까지 확인할 수 있습니다.

```bash
source ~/ur5_sim_ws/setup_sim.bash
ros2 launch ur5_grasp ur5_grasp.launch.py \
  object_class:=duplo gui:=true execution_enabled:=false
```

**터미널 2**에서 실행 결과를 구독합니다.

```bash
source ~/ur5_sim_ws/setup_sim.bash
ros2 topic echo /grasp/ur5/result
```

**터미널 3**에서 로봇과 컨트롤러가 준비된 후 수직 파지 후보를 한 번 보냅니다.

```bash
source ~/ur5_sim_ws/setup_sim.bash
ros2 run ur5_grasp manual_pick_node
```

계획이 성공하면 터미널 1에서 Ctrl+C로 종료하고 `execution_enabled:=true`로 바꿔 재시작합니다. 준비가 끝난 뒤 터미널 3에서 후보를 다시 전송하면 Gazebo에서 파지와 이송을 실행합니다.

망치를 테스트할 때는 launch 명령에 `object_class:=hammer`를 지정하고 후보도 `ros2 run ur5_grasp manual_pick_node --ros-args -p object_class:=hammer`로 보냅니다.

## 4. OpenMANIPULATOR-X와 연동

시뮬레이션을 실행한 상태에서 새 터미널에 브리지를 시작합니다.

```bash
source ~/ur5_sim_ws/setup_sim.bash
export GRASP_PHYSICAL_DOMAIN_ID=4
export GRASP_SIMULATION_DOMAIN_ID=44
ros2 run ur5_grasp domain_bridge_node
```

실물 PC에서는 하드웨어, MoveIt, 비전을 준비한 뒤 아래 명령으로 제어 노드를 한 번만 시작합니다. 실물 팔이 인식 자세로 이동하므로 작업 공간을 먼저 비웁니다.

```bash
source ~/grasp_ws/install/setup.bash
export ROS_DOMAIN_ID=4
ros2 launch grasp_control grasp_control.launch.py fallback_backend:=ur5
```

실물 측에서 파지를 요청하면 라우터가 OpenMANIPULATOR-X의 경로를 먼저 검사합니다. 실물에서 실행할 수 없는 후보만 브리지를 통해 전달합니다.

| 방향 | 토픽 |
| --- | --- |
| 실물 4 → 시뮬레이션 44 | `/grasp/ur5/candidate`, `/grasp/ur5/reset` |
| 시뮬레이션 44 → 실물 4 | `/grasp/ur5/result`, `/grasp/ur5/reset_done` |

## 5. 파지 계획 방식과 검증 범위

- **물체 배치** — 카메라에서 추정한 물체와 그리퍼의 회전을 각각 사용합니다. 시뮬레이션의 XY 위치는 고정하고 물체의 가장 낮은 점이 테이블에 닿도록 Z를 계산합니다.
- **충돌 검사** — Gazebo에 생성한 물체와 같은 형상을 MoveIt PlanningScene에 등록합니다. 망치는 원통형 손잡이와 직육면체 머리로 모델링합니다.
- **경로 선택** — 그리퍼를 180° 돌린 대칭 자세까지 고려해 접근, 파지, 들어 올리기, 이송, 내려놓기 경로를 계획합니다. 유효한 경로 중 관절 이동 비용이 작은 쪽을 선택합니다.
- **파지 판정** — Gazebo Link Attacher로 물체를 로봇에 부착하고 MoveIt의 부착 상태를 동기화합니다. 실험의 38/38 성공은 이 조건에서의 이송 결과이며, 실제 마찰과 그리퍼 파지력은 검증 범위에서 제외됩니다.

[물체 치수와 제어 파라미터](src/ur5_grasp/config/ur5_grasp.yaml) · [노드별 구현 설명](src/ur5_grasp/README.md) · [개발 및 검증 기록](WORK_LOG.md)

## 기반 프로젝트와 라이선스

[UR5e_robotiq85_pick-place](https://github.com/Shu980101/UR5e_robotiq85_pick-place/tree/4455566b3ec6a4b1983aef8d0553eef3ea9d9fcd)를 서브모듈로 사용합니다. 외부 소스에는 각 프로젝트의 라이선스가 적용되며, 이 저장소에서 개발한 `ur5_grasp` 패키지는 Apache-2.0을 따릅니다.
