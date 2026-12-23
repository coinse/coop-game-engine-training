# Week 03 — OS: Concurrency

- **Period:** 2027.01.11 – 2027.01.17
- **Topic:** Threads and Synchronization
- **Language:** C++ (C++11 or later)

## Learning Objectives

- Process와 Thread의 차이 및 Thread 간 공유되는 자원을 이해한다.
- Thread 생성과 종료 대기의 기본 동작을 이해한다.
- Race Condition, Critical Section, Atomicity의 개념을 이해한다.
- Mutex를 이용한 Mutual Exclusion의 원리를 이해한다.
- 동기화 방식에 따른 성능 차이를 측정하고 분석한다.

## Study Materials

주교재: [Operating Systems: Three Easy Pieces (OSTEP)](https://pages.cs.wisc.edu/~remzi/OSTEP/)

### Required Reading

| Chapter | Material | Section | Key Concepts |
| --- | --- | --- | --- |
| 26 | [Concurrency: An Introduction](https://pages.cs.wisc.edu/~remzi/OSTEP/threads-intro.pdf) | 도입부, 26.1–26.5 | Thread, Shared Data, Race Condition, Critical Section, Atomicity |
| 27 | [Interlude: Thread API](https://pages.cs.wisc.edu/~remzi/OSTEP/threads-api.pdf) | 27.1–27.3 | Thread Creation, Thread Completion, Lock |
| 28 | [Locks](https://pages.cs.wisc.edu/~remzi/OSTEP/threads-locks.pdf) | 28.1–28.4 | Mutex, Mutual Exclusion, Lock Performance |

위의 핵심 개념을 중심으로 학습한다. Lock의 내부 구현, Semaphore, Condition Variable, Deadlock은 이번 주차의 필수 학습 범위에 포함하지 않는다.

### Programming References

OSTEP은 POSIX Thread를 기반으로 설명하지만, 이번 실습에서는 C++ 표준 라이브러리를 사용한다.

- [std::thread](https://en.cppreference.com/w/cpp/thread/thread)
- [std::thread::join](https://en.cppreference.com/w/cpp/thread/thread/join)
- [std::mutex](https://en.cppreference.com/w/cpp/thread/mutex)
- [std::lock_guard](https://en.cppreference.com/w/cpp/thread/lock_guard)
- [Multi-threaded Executions and Data Races](https://en.cppreference.com/w/cpp/language/multithread)

## Assignment: Parallel Terrain Data Processing

2주차에서 구현한 Height Map 데이터 순회 프로그램을 활용하여 배열의 모든 원소의 합을 여러 스레드로 계산한다. 공유 데이터에서 발생할 수 있는 동기화 문제를 분석하고, 두 가지 동기화 방식의 성능을 비교한다.

### Task 1. Multithreading and Synchronization

#### Part A. Thread Creation and Race Condition

1024 × 1024 크기의 정수 배열을 Row-major Order로 저장하고, 배열의 모든 원소의 합을 계산한다. 합을 저장하는 데에는 충분한 크기의 정수형(예: 64-bit 정수)을 사용한다.

Single-thread 방식에서는 Main Thread가 전체 배열을 처리한다. Multi-thread 방식에서는 배열을 서로 겹치지 않는 네 개의 연속된 범위로 나누어 각각 처리하도록 설계한다.

```text
Array (1,048,576 elements)

|    Range 1    |    Range 2    |    Range 3    |    Range 4    |
        |               |               |               |
     Thread 1        Thread 2        Thread 3        Thread 4
```

#### Instructions

1. 배열을 초기화하고, Single-thread 방식으로 모든 원소의 합을 계산한다. 이후 실험의 정답 및 성능 비교 기준으로 사용한다.
2. 네 개의 Worker Thread에 할당할 배열 범위를 설계한다. 모든 원소가 누락이나 중복 없이 정확히 한 번씩 처리되도록 한다.
3. 각 스레드가 자신의 범위를 순회하면서 하나의 공유 변수 `total_sum`을 갱신한다고 가정한다.

   ```cpp
   total_sum += data[i];
   ```

   두 스레드가 위 연산을 동시에 수행할 경우 갱신 결과가 손실될 수 있는 실행 순서(읽기, 계산, 쓰기)를 예시와 함께 설명한다.
4. 모든 Worker Thread를 먼저 생성하고, 이후 `join()`을 통해 작업 완료를 기다리는 구조를 설계한다. 실제 Multi-thread 구현은 Part B에서 진행한다.

동기화 없이 일반 공유 변수를 동시에 갱신하는 코드는 C++에서 Data Race로 인한 Undefined Behavior를 일으킨다. 따라서 잘못된 결과가 반드시 관찰되는 것은 아니다. 동기화 없는 코드의 구현 및 실행은 선택 사항이며, 해당 코드는 성능 비교에서 제외한다.

#### Part B. Synchronization and Performance Optimization

Part A에서 분석한 공유 변수 갱신 문제를 아래 두 가지 방법으로 해결한다.

| Method | Description |
| --- | --- |
| Multi-thread with Mutex | 모든 Worker Thread가 하나의 공유 변수에 합을 누적한다. 원소를 더할 때마다 동일한 Mutex를 획득하고 해제한다. |
| Multi-thread with Local Sum | 각 Worker Thread가 자신의 지역 변수에 합을 누적하고, 완료 시 자신의 결과를 별도의 저장 위치에 기록한다. Main Thread는 모든 Worker Thread가 종료된 후 각 결과를 합산한다. |

1. `std::thread`와 `std::mutex` 등을 사용하여 두 가지 방식을 각각 구현한다. 두 방식 모두 네 개의 Worker Thread와 동일한 배열 범위 분할을 사용한다.
2. 각 방식의 계산 결과가 Part A의 Single-thread 결과와 동일한지 매 측정에서 확인한다.
3. 세 방식의 성능을 비교하기 전에 예상 결과와 그 이유를 정리한다.
4. 아래 성능 측정 조건에 따라 각 방식의 실행 시간을 측정하고, 다음과 같은 표로 결과를 정리한다.

   | Method | Worker Threads | Sum | Execution Time (ms) | Speedup |
   | --- | ---: | ---: | ---: | ---: |
   | Single-thread (Baseline) | 0 | | | 1.0 |
   | Multi-thread with Mutex | 4 | | | |
   | Multi-thread with Local Sum | 4 | | | |

   `Speedup = Single-thread Time / Measured Time`

   Single-thread 방식은 Main Thread에서 계산하므로 별도의 Worker Thread를 생성하지 않는다.

5. Mutex 사용으로 발생하는 비용과 Local Sum 방식의 성능 차이를 분석한다. Multi-thread 방식이 Single-thread 방식보다 반드시 빠른 결과를 얻을 필요는 없다.

실행 환경에 따라 배열 크기는 조정할 수 있다. 스레드 개수를 변경하는 추가 실험은 선택 사항이다.

#### Performance Measurement Guidelines

- 모든 방식에 동일한 배열 데이터, 순회 방향 및 컴파일 최적화 옵션을 사용한다.
- 입력 배열의 메모리 할당 및 초기화, 결과 검증 및 출력 시간은 측정에서 제외한다.
- Multi-thread 방식은 Worker Thread 생성부터 모든 `join()` 완료 및 최종 결과 합산까지의 시간을 포함하여 측정한다.
- 각 실행에서 합을 초기화하고, 워밍업 이후 각 방식의 실행 시간을 최소 10회 측정하여 중앙값(Median)을 기록한다. 가능하면 측정 순서를 번갈아 가며 실행한다.
- 계산 결과를 실제로 검증하거나 출력하여 컴파일러 최적화에 의해 측정할 연산이 제거되지 않도록 주의한다.
- 2주차와 동일하게 `std::chrono::steady_clock`과 같은 단조 증가 시간 측정 방법을 사용한다.

실행 시간에는 동기화뿐 아니라 스레드 생성, 스케줄링, 메모리 접근 등의 비용도 반영될 수 있다는 점에 유의한다.

### Discussion Questions

보고서에는 다음 질문에 대한 답변을 간단히 포함한다.

1. Process와 Thread의 차이는 무엇이며, 동일한 Process 내의 Thread들은 어떤 자원을 공유하고 어떤 자원을 독립적으로 사용하는가?
2. Race Condition과 Critical Section은 무엇이며, 공유 변수 갱신 과정에서 왜 문제가 발생할 수 있는가?
3. Mutex는 어떻게 Mutual Exclusion을 보장하는가?
4. Thread의 작업이 종료될 때까지 기다리는 `join()`은 왜 필요한가?

## Deliverables

- 실습 소스코드 (예: `src/parallel_traversal.cpp`)
- [Weekly Report](../../templates/weekly-report.md)를 활용한 `report.md`
  - 실행 환경(CPU, OS, 컴파일러 버전 및 최적화 옵션)과 실행 방법
  - 배열 범위 분할 방식 및 Race Condition 분석
  - 각 방식의 계산 결과 및 기능 정확성 확인
  - 실행 시간과 Speedup 비교 표
  - 실험 결과에 대한 해석 및 Discussion Questions에 대한 답변

보고서는 간결하게 작성하며, 별도의 Unity 프로젝트나 추가 동기화 기법 구현은 요구하지 않는다.

## Submission

최상위 README의 [Submission Guidelines](../../README.md#submission-guidelines)에 따라 `submission/week03` 브랜치에서 실습을 진행하고 Pull Request를 제출한다.