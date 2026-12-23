# Week 04 — C# & Unity Runtime

- **Period:** 2027.01.18 – 2027.01.24
- **Topic:** Value and Reference Types, Garbage Collection, Unity Lifecycle, Asynchronous Programming
- **Environment:** C#, Unity 6

## Learning Objectives

- C#의 Value Type과 Reference Type의 차이를 이해한다.
- Managed Memory와 Garbage Collection(GC)의 기본 동작 및 Collection의 메모리 할당과 재사용 원리를 이해한다.
- Unity의 주요 Lifecycle Function과 프레임 단위 실행 구조를 이해한다.
- 동기 대기와 비동기 대기가 게임의 Main Thread에 미치는 영향을 비교한다.
- 이후 주차에서 활용할 Unity 프로젝트를 직접 구현한다.

## Study Materials

### Required Reading

| Material | Section | Key Concepts |
| --- | --- | --- |
| [The C# Type System](https://learn.microsoft.com/en-us/dotnet/csharp/fundamentals/types/) | Value types and reference types | `struct`, `class`, 값 복사, 참조 복사 |
| [Garbage Collector Overview](https://docs.unity3d.com/6000.0/Documentation/Manual/performance-garbage-collector.html) | 본문, Temporary allocations | Managed Heap, GC, 프레임별 메모리 할당 |
| [Pooling and Reusing Objects](https://docs.unity3d.com/6000.0/Documentation/Manual/performance-reusable-code.html) | Pooling and reusing collection types | Collection 재사용, `List.Clear()` |
| [Event Function Execution Order](https://docs.unity3d.com/6000.0/Documentation/Manual/execution-order.html) | Lifecycle diagram | Unity Lifecycle, Frame Update |
| [Task Asynchronous Programming Model](https://learn.microsoft.com/en-us/dotnet/csharp/asynchronous-programming/task-asynchronous-programming-model) | Threads, Async and await | Blocking, Non-blocking, `async/await` |

### Programming References

- [MonoBehaviour](https://docs.unity3d.com/6000.0/Documentation/ScriptReference/MonoBehaviour.html) — Messages: `Awake`, `Start`, `Update`, `FixedUpdate`, `LateUpdate`, `OnDisable`, `OnDestroy`
- [Thread.Sleep](https://learn.microsoft.com/en-us/dotnet/api/system.threading.thread.sleep)
- [Task.Delay](https://learn.microsoft.com/en-us/dotnet/api/system.threading.tasks.task.delay)

이번 주차는 C# 및 Unity Runtime의 동작 원리에 집중한다. 실행 시간, 메모리 할당량 등의 정량적 성능 측정 및 Unity Profiler를 활용한 분석은 5주차에서 진행한다.

## Assignment: Robot Assault

플레이어가 로봇을 공격하고 모든 로봇을 파괴하면 다음 Stage로 진행하는 간단한 3D 게임을 구현한다. 해당 프로젝트는 4–8주차의 공통 실습 프로젝트로 사용한다.

완성된 소스코드는 제공하지 않으며, 아래 요구사항을 바탕으로 직접 설계하고 구현한다. 게임의 외형과 구체적인 설계 방식은 자유롭게 결정할 수 있다. 게임의 완성도보다 런타임 동작 원리와 기능 정확성에 집중한다.

### Task 1. Robot Assault: Basic Gameplay

다음 기능을 포함하는 Unity 프로젝트를 `project/` 아래에 생성한다.

| Feature | Description |
| --- | --- |
| Robot | 각 로봇은 고유한 ID와 HP를 가지며 화면에서 구분할 수 있어야 한다. |
| Attack | 마우스로 로봇을 공격하고 명중 시 HP를 50 감소시킨다. HP가 0 이하인 로봇은 파괴되거나 비활성화된다. |
| Reload | 남은 탄약을 표시하고, 재장전 기능을 구현한다. 구체적인 재장전 대기 방식은 Task 4에서 구현한다. |
| Stage | 모든 로봇을 파괴하면 다음 Stage로 진행한다. 3개의 Stage를 구현한다. |
| Game Status | 현재 Stage, 남은 로봇 수, 탄약 및 재장전 상태를 확인할 수 있도록 한다. |

Stage 구성 예시는 다음과 같다.

| Stage | Robot Count | Initial HP |
| --- | ---: | --- |
| 1 | 6 | 50 또는 100 |
| 2 | 9 | 100 |
| 3 | 12 | 100 또는 150 |

Cube 등 Unity 기본 Primitive를 사용해도 된다. 로봇의 간단한 움직임 또는 프레임마다 갱신되는 표시를 추가하여 게임이 멈추는지 관찰할 수 있도록 한다. 복잡한 AI, 캐릭터 이동, 스토리, 애니메이션 및 외부 에셋은 요구하지 않는다.

#### Unity Lifecycle

1. 게임의 초기화, 프레임별 갱신 및 필요한 상태 정리 작업을 적절한 Lifecycle Function에 배치한다.
2. 하나의 로봇 또는 실습용 컴포넌트에서 `Awake()`, `Start()`, `Update()`의 첫 번째 호출을 로그로 확인한다.
3. 해당 객체를 파괴할 때 `OnDestroy()`가 호출되는지 관찰한다. 로봇을 비활성화하는 방식이라면 `OnDisable()`과 `OnDestroy()`의 호출 시점 차이를 간단히 확인한다.
4. 각 Lifecycle Function에 작업을 배치한 이유를 설명한다.

로그는 호출 순서를 확인하는 데 필요한 정도로만 출력한다.

### Task 2. Value Type vs Reference Type

로봇의 상태(ID, HP)를 나타내는 동일한 멤버를 가진 일반 C# `struct`와 `class`를 각각 구현한다. `MonoBehaviour` 자체를 두 타입으로 구현할 필요는 없다.

1. 초기 HP가 100인 상태를 각각 생성한다.
2. 각 상태를 새로운 변수에 대입한 뒤, 새 변수를 통해 HP를 50 감소시킨다.
3. 원본과 대입한 변수의 HP를 출력하고 결과를 비교한다.
4. 값 복사와 참조 복사의 차이를 설명한다.

| Type | Original HP after Modification | Assigned Variable HP |
| --- | ---: | ---: |
| `struct` | | |
| `class` | | |

### Task 3. Radar: Memory Allocation and GC

현재 한 번의 공격으로 파괴할 수 있는 로봇을 탐색하는 Radar 시스템을 구현한다. 매 프레임 로봇 데이터를 순회하여 `0 < HP <= 50`인 로봇의 ID를 `List<int>`에 저장한다.

#### New List vs Reuse List

| Method | Description |
| --- | --- |
| New List (Baseline) | 매 프레임 새 `List<int>`를 생성하고 탐색 결과를 저장한다. |
| Reuse List | 최초에 생성한 `List<int>`를 매 프레임 `Clear()`한 후 재사용한다. |

1. 두 방식에 동일한 탐색 로직을 사용하고, 동일한 로봇 데이터에 대해 결과 ID 목록이 정확히 일치하는지 확인한다. HP가 0, 1, 50, 51인 경계값도 확인한다.
2. 로봇의 HP가 변경되거나 로봇이 파괴되었을 때 다음 탐색 결과에 정확히 반영되는지 확인한다.
3. 디버거 또는 `ReferenceEquals()`를 사용하여 연속된 두 번의 탐색에서 같은 List 객체를 사용하는지 확인한다. 객체 비교용 이전 참조는 확인 후 유지할 필요가 없다.
4. Reuse List에서 `Clear()` 호출 전후의 `Count`와 `Capacity`를 비교한다. 이후 원소를 다시 추가하여 List가 어떻게 재사용되는지 확인한다.
5. 두 방식의 메모리 할당 및 객체 참조 관계를 설명하고, 더 이상 참조되지 않는 객체를 GC가 어떻게 처리하는지 정리한다.

| State | Count | Capacity |
| --- | ---: | ---: |
| Before Clear | | |
| After Clear | | |
| After Adding Elements | | |

이번 주차에는 게임 내 로봇 데이터 또는 소규모 테스트 데이터로 확인하면 충분하다. 대규모 가상 데이터 생성 및 성능 측정은 요구하지 않는다. 이후 5주차 실험을 위해 두 방식을 모두 유지하고 쉽게 전환할 수 있도록 구현한다.

### Task 4. Blocking vs Asynchronous Reload

Task 1의 재장전을 아래 두 방식으로 구현하고 비교한다.

| Method | Description |
| --- | --- |
| Blocking | Main Thread에서 `Thread.Sleep(1000)`을 사용하여 재장전한다. |
| Asynchronous | Main Thread에서 시작한 비동기 함수에서 `await Task.Delay(1000)`을 사용하여 재장전한다. |

1. 두 방식 모두 약 1초 후 탄약을 보충하도록 구현하고 재장전 중 공격 및 중복 재장전을 제한한다.
2. 재장전 시작과 완료 시점에 로그를 남긴다. 재장전 대기 중 `Update()`가 계속 호출되는지 간단한 로그, 호출 횟수 또는 프레임별 화면 갱신을 통해 관찰한다.
3. 두 방식에서 재장전 완료 후 탄약이 정상적으로 보충되는지 확인한다.
4. 대기하는 동안 Main Thread의 실행 흐름에 어떤 차이가 있는지 설명한다.

| Method | Update Called during Reload? | Robot Movement or Screen Update | Ammo Refilled? |
| --- | --- | --- | --- |
| Blocking | | | |
| Asynchronous | | | |

Blocking 방식은 비교 실험에만 사용하고 일반 게임 동작에서는 비동기 방식을 사용한다. 비동기 실험에서 `Task.Run()`을 별도로 사용하거나 Main Thread에서 `Wait()` 또는 `.Result`로 완료를 기다리지 않는다. 재장전 중 중복 실행을 방지하고, 객체가 파괴된 이후의 상태 갱신에도 주의한다.

### Discussion Questions

보고서에는 다음 질문에 대한 답변을 간단히 포함한다.

1. C#에서 Value Type과 Reference Type의 대입 동작은 어떻게 다른가? Task 2의 결과와 연결하여 설명한다.
2. `Awake`, `Start`, `Update`, `FixedUpdate`, `LateUpdate`, `OnDestroy`는 각각 어떤 상황에서 호출되는가?
3. 매 프레임 새로운 Collection을 생성하면 GC 및 게임 성능에 어떤 영향을 줄 수 있는가? 기존 Collection을 재사용하면 어떤 비용을 줄일 수 있는가?
4. `List.Clear()`를 호출하면 `Count`와 `Capacity`는 어떻게 변하는가? 기존 List를 다시 사용할 수 있는 이유는 무엇인가?
5. `async/await`를 사용하면 항상 새로운 Thread가 생성되는가? Task 4에서 두 재장전 방식의 반응성이 달랐다면 그 이유는 무엇인가?

## Deliverables

- 직접 구현한 Unity 프로젝트 (`project/`)
  - 실행할 Scene 및 조작 방법 명시
  - Unity 버전, `Assets/`(메타 파일 포함), `Packages/`, `ProjectSettings/` 포함
  - 생성된 `Library/`, `Temp/`, `Logs/` 및 빌드 결과물 제외
- [Weekly Report](../../templates/weekly-report.md)를 활용한 `report.md`
  - 주요 기능 구현, Lifecycle 호출 순서 및 선택 이유
  - Value Type과 Reference Type 실험 결과
  - Radar 결과 일치 여부, List 재사용 관찰 결과 및 메모리 관리 방식의 차이
  - 재장전 중 Update 호출 및 게임 동작 관찰 결과
  - 관찰 결과에 대한 해석 및 Discussion Questions에 대한 답변

## Submission

최상위 README의 [Submission Guidelines](../../README.md#submission-guidelines)에 따라 `submission/week04` 브랜치에서 실습을 진행하고 Pull Request를 제출한다.