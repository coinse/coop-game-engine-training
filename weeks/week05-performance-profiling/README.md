# Week 05 — Performance Profiling

- **Period:** 2027.01.25 – 2027.01.31
- **Topic:** CPU Profiling, Memory Allocation Analysis, Memory Profiling
- **Environment:** C#, Unity 6, Robot Assault (Week 04)

## Learning Objectives

- Unity Profiler의 CPU Usage 모듈과 Timeline, Hierarchy View를 이해한다.
- `ProfilerMarker`를 사용하여 특정 코드 영역의 성능을 측정한다.
- 동일한 기능을 수행하는 코드의 실행 시간 및 Managed Memory 할당량을 비교한다.
- Main Thread의 Blocking으로 발생하는 프레임 지연을 분석한다.
- Memory Profiler를 사용하여 특정 시점의 메모리 상태와 객체 생명주기를 분석한다.

## Study Materials

### Required Reading

| Material | Section | Key Concepts |
| --- | --- | --- |
| [CPU Usage Profiler Module](https://docs.unity3d.com/6000.0/Documentation/Manual/ProfilerCPU.html) | Chart categories, Timeline tooltips, Hierarchy columns | CPU Usage, Frame Time, Time ms, Self ms |
| [Adding Profiler Markers to Your Code](https://docs.unity3d.com/6000.0/Documentation/Manual/profiler-add-markers-code.html) | Marking up your code | `ProfilerMarker`, 코드 영역별 측정 |
| [Tracking Garbage Collection Allocations](https://docs.unity3d.com/6000.0/Documentation/Manual/performance-track-garbage-collection.html) | Tracking allocations with the CPU Usage module | `GC.Alloc`, Managed Memory Allocation |
| [Capture and Import Snapshots](https://docs.unity3d.com/Packages/com.unity.memoryprofiler@1.1/manual/snapshot-capture.html) | Capture a snapshot | Memory Snapshot 생성 |
| [Compare Two Snapshots](https://docs.unity3d.com/Packages/com.unity.memoryprofiler@1.1/manual/snapshots-comparison.html) | Summary comparison, Unity Objects comparison, All Of Memory comparison | Snapshot 비교, 객체 및 메모리 분석 |

### Programming References

- [Install the Memory Profiler Package](https://docs.unity3d.com/Packages/com.unity.memoryprofiler@1.1/manual/memory-profiler-install.html)

이번 주차는 Unity Profiler 및 Memory Profiler를 활용한 성능 측정과 결과 분석에 집중한다. 별도의 게임 기능이나 새로운 최적화 기법을 구현할 필요는 없다. 그래픽스 프로파일링과 RenderDoc 실습은 8주차에서 진행한다.

## Assignment: Profiling Robot Assault

4주차에서 구현한 Robot Assault 프로젝트를 활용한다. Radar의 메모리 관리 방식과 재장전 방식에 따른 성능 차이를 분석하고, Memory Profiler를 통해 게임 내 객체와 메모리 상태를 확인한다.

### Task 1. Unity Profiler: CPU Profiling

`Window > Analysis > Profiler`에서 Unity Profiler를 열고 CPU Usage 모듈을 이용한다.

#### Part A. Radar Performance

4주차에 구현한 Radar 시스템의 New List와 Reuse List 방식을 비교한다.

1. 기존 탐색 로직을 재사용하여 로봇 상태(ID, HP)를 나타내는 테스트 데이터를 100, 1,000, 10,000개 생성할 수 있도록 한다. 실제 GameObject를 해당 개수만큼 생성하지 않는다.
2. 두 방식 모두 동일한 ID와 HP 데이터에서 `0 < HP <= 50`인 로봇의 ID를 탐색하도록 한다. 결과 ID 목록이 정확히 일치하는지 확인한다.
3. 각 방식의 탐색 코드에 `ProfilerMarker`를 추가하여 측정할 코드 영역을 구분한다.
4. 데이터 크기를 변경하면서 각 방식의 실행 시간과 `GC.Alloc`을 CPU Usage의 Hierarchy View에서 확인한다.
5. 측정 결과를 아래와 같은 표로 정리하고 데이터 크기 및 List 재사용에 따른 차이를 설명한다.

| Data Size | New List GC.Alloc (B/frame) | Reuse List GC.Alloc (B/frame) | New List Time (ms) | Reuse List Time (ms) |
| ---: | ---: | ---: | ---: | ---: |
| 100 | | | | |
| 1,000 | | | | |
| 10,000 | | | | |

#### Performance Measurement Guidelines

- 동일한 실행 환경, 입력 데이터 및 렌더링 조건에서 두 방식을 비교한다.
- 각 데이터 크기에서 두 List의 초기 Capacity를 동일하게 설정하고 충분한 공간을 확보한다.
- 매 프레임 한 번 탐색을 수행한다. New List의 List 생성 비용과 Reuse List의 `Clear()` 비용은 측정에 포함한다.
- 테스트 데이터 초기화, Reuse List의 최초 생성, 결과 검증 및 로그 출력은 측정 영역에서 제외한다.
- 측정 중 로봇 공격, Stage 전환 및 재장전을 수행하지 않는다.
- 워밍업 이후 각 조건에서 최소 10개 프레임을 측정하여 Radar Marker의 `Time ms`와 `GC.Alloc`의 중앙값(Median)을 기록한다.
- Deep Profile은 비활성화하고, 측정 중 불필요한 로그 출력을 제한한다.

`GC.Alloc`은 해당 코드에서 Managed Memory에 할당한 바이트 수를 의미하며, GC 실행 횟수나 전체 메모리 사용량을 의미하지 않는다. 실행 시간이 너무 작아 차이를 구분하기 어려운 경우 그 한계를 기록한다.

#### Part B. Reload Performance

4주차에 구현한 Blocking Reload와 Asynchronous Reload를 CPU Usage의 Timeline View에서 비교한다.

| Method | Description |
| --- | --- |
| Blocking | `Thread.Sleep(1000)`을 사용한 재장전 |
| Asynchronous | `await Task.Delay(1000)`을 사용한 재장전 |

1. 동일한 게임 상태와 탄약 개수에서 각 방식의 재장전을 실행한다.
2. 재장전 시작부터 완료까지의 프레임을 기록한다.
3. Timeline View에서 Main Thread의 실행 흐름과 가장 긴 프레임을 확인한다.
4. 두 방식의 재장전을 각각 최소 3회 반복하고, 매 실행의 최대 Frame Time을 구한 후 그 중앙값을 기록한다.
5. 재장전 후 탄약이 정상적으로 보충되는지 확인하고 프레임 지연에 차이가 발생하는 이유를 설명한다.

| Method | Max Frame Time (ms, median of 3 runs) | Main Thread State during Reload | Ammo After Reload |
| --- | ---: | --- | ---: |
| Blocking | | | |
| Asynchronous | | | |

재장전 자체의 대기 시간과 게임의 Frame Time을 구분하여 분석한다. Blocking 방식의 긴 대기 시간이 그만큼의 CPU 연산량을 의미하는 것은 아니다.

### Task 2. Memory Profiler: Memory Snapshot Analysis

Package Manager에서 Memory Profiler 패키지(`com.unity.memoryprofiler`)를 설치한다. `Window > Analysis > Memory Profiler`를 열어 Robot Assault의 객체 및 메모리 상태를 분석한다.

#### Part A. Capture Memory Snapshots

가상 데이터 실험을 종료하고 일반적인 게임 실행 상태에서 다음 두 시점의 Snapshot을 생성한다.

| Snapshot | Description |
| --- | --- |
| Snapshot A | 마지막 Stage의 로봇이 모두 생성되어 있는 상태 |
| Snapshot B | 동일한 Stage의 모든 로봇을 파괴하거나 비활성화한 이후의 상태 |

두 Snapshot은 동일한 실행 세션 및 프로파일링 대상(Editor 또는 Player)에서 생성한다. Snapshot B는 객체 제거 또는 비활성화 이후 몇 프레임이 지나 상태가 안정된 시점에서 생성한다. 재장전이나 Stage 초기화를 진행하는 동안에는 Snapshot을 생성하지 않는다.

#### Part B. Compare Memory Snapshots

1. Compare Snapshots 기능을 사용하여 Snapshot A와 B를 비교한다.
2. Summary 및 All Of Memory에서 Managed Memory와 Native Memory의 상태를 확인한다. 사용 중인 패키지에 표시되는 지표의 이름과 단위를 기록한다.
3. Unity Objects에서 로봇과 관련된 동일한 GameObject 또는 컴포넌트 유형을 선택하여 객체 개수와 메모리 사용량의 변화를 비교한다.
4. 로봇 제거 방법(`Destroy()` 또는 `SetActive(false)`)과 관찰 결과를 연결하여 설명한다.

| Metric | Snapshot A | Snapshot B |
| --- | ---: | ---: |
| Managed Memory | | |
| Native Memory | | |
| Robot-related Object Count | | |
| Robot-related Object Memory | | |

메모리 사용량이 반드시 감소할 필요는 없다. 비활성화된 GameObject나 참조가 유지되는 객체, 공유 리소스 등이 메모리에 남아 있을 수 있으며, GC 및 메모리 예약 상태에 따라서도 측정값이 달라질 수 있다. 두 Snapshot의 차이만으로 Memory Leak 여부를 확정하지 않는다.

## Experiment Environment

- Unity Editor의 Play Mode에서 실습해도 된다. 별도의 모바일 빌드나 실제 기기는 요구하지 않는다.
- Unity 버전, OS, 하드웨어, 프로파일링 대상 및 Memory Profiler 패키지 버전을 기록한다.
- 서로 다른 실행 환경의 결과를 직접 비교하지 않는다. Editor 측정에는 Editor 자체의 비용이 포함될 수 있으므로 실제 Player 빌드의 성능과 동일하다고 가정하지 않는다.

### Discussion Questions

보고서에는 다음 질문에 대한 답변을 간단히 포함한다.

1. CPU Usage의 Timeline View와 Hierarchy View는 각각 어떤 정보를 확인하는 데 적합한가?
2. `ProfilerMarker`를 사용하는 이유는 무엇이며, `Time ms`와 `Self ms`는 어떻게 다른가?
3. Radar에서 `GC.Alloc`이 의미하는 것은 무엇이며, 두 구현 방식의 할당량 차이는 왜 발생하는가?
4. Blocking Reload와 Asynchronous Reload에서 프레임 지연에 차이가 발생한 이유는 무엇인가?
5. Memory Snapshot을 비교하면 어떤 정보를 확인할 수 있는가? Task 2의 결과에서 로봇의 파괴 또는 비활성화가 메모리 상태에 어떻게 반영되었는가?

## Deliverables

- 프로파일링 및 테스트 데이터 생성을 위해 수정한 Unity 프로젝트 (`project/`)
- [Weekly Report](../../templates/weekly-report.md)를 활용한 `report.md`
  - 실험 환경 및 재현 절차
  - Radar의 실행 시간 및 GC.Alloc 비교 표와 기능 정확성 확인 결과
  - 재장전의 Timeline 분석 및 Frame Time 비교 결과
  - Memory Snapshot 비교 표 및 결과 해석
  - Discussion Questions에 대한 답변
- 대표 Profiler 화면 (Radar Hierarchy, 재장전 Timeline, Memory Snapshot 비교 화면)

대용량 Profiler 기록 파일 및 Memory Snapshot 파일은 저장소에 포함하지 않는다. 필요한 결과는 표와 화면 캡처로 정리한다.

## Submission

최상위 README의 [Submission Guidelines](../../README.md#submission-guidelines)에 따라 `submission/week05` 브랜치에서 실습을 진행하고 Pull Request를 제출한다.