# Week 02 — Computer Architecture

- **Period:** 2027.01.04 – 2027.01.10
- **Topic:** Memory Hierarchy and CPU Cache
- **Language:** C or C++

## Learning Objectives

- Memory Hierarchy와 CPU Cache의 역할을 이해한다.
- Cache Line(Cache Block), Cache Hit, Cache Miss의 기본 개념을 이해한다.
- Temporal Locality와 Spatial Locality의 차이를 이해한다.
- 메모리 접근 순서와 데이터 크기에 따른 프로그램의 성능 차이를 관찰한다.
- 동일한 기능을 수행하는 코드의 실행 시간을 측정하고 결과를 분석한다.

## Study Materials

주교재: University of Washington — CSE 351: The Hardware/Software Interface

### Required Reading

- [Lecture 16. Caches I](https://courses.cs.washington.edu/courses/cse351/22au/lectures/16/CSE351-L16-caches-I_22au_ink.pdf)

| Slide | Key Concepts |
| --- | --- |
| 16–19 | Cache Block, Cache Hit, Cache Miss |
| 20–22 | Temporal Locality, Spatial Locality |
| 23–26 | Row-wise Traversal, Column-wise Traversal |
| 29–31 | Cache Performance Metrics |
| 32–34 | Multi-level Cache, Memory Hierarchy |

위의 핵심 개념을 중심으로 학습한다. 세부적인 Cache Mapping이나 Cache Replacement Policy를 별도로 학습할 필요는 없다.

## Assignment: Cache-Friendly Terrain Data Traversal

게임의 지형 높이 정보(Height Map)를 나타내는 2차원 정수 배열을 생성하고, 모든 원소의 합을 계산하는 C 또는 C++ 프로그램을 구현한다. 실제 게임이나 Unity 프로젝트를 구현할 필요는 없다.

### Task 1. Memory Access Patterns and Performance

#### Part A. Compare Memory Access Patterns

512 × 512 크기의 정수 배열을 동적으로 할당하고, 동일한 지형 데이터에 대해 아래 두 가지 접근 방식을 구현한다.

| Method | Access Pattern |
| --- | --- |
| Row-wise Traversal | 행을 기준으로 순회하며 같은 행의 원소에 연속적으로 접근 |
| Column-wise Traversal | 열을 기준으로 순회하며 같은 열의 원소에 접근 |

예를 들어, 3 × 3 배열의 경우 접근 순서는 다음과 같다.

```text
Row-wise Traversal       Column-wise Traversal
+---+---+---+             +---+---+---+
| 1 | 2 | 3 |             | 1 | 4 | 7 |
+---+---+---+             +---+---+---+
| 4 | 5 | 6 |             | 2 | 5 | 8 |
+---+---+---+             +---+---+---+
| 7 | 8 | 9 |             | 3 | 6 | 9 |
+---+---+---+             +---+---+---+
```

위 숫자는 배열의 값이 아니라 각 원소에 접근하는 순서를 의미한다.

#### Instructions

1. 하나의 연속된 메모리 공간에 2차원 배열을 Row-major Order로 저장한다. 1차원 동적 배열을 사용하고 `row * N + col`로 접근해도 된다.
2. 배열을 정수 값으로 초기화하고, 두 가지 방식으로 모든 원소의 합을 계산하는 함수를 각각 구현한다. 합을 저장하는 데에는 충분한 크기의 정수형(예: 64-bit 정수)을 사용한다.
3. 두 함수가 동일한 합을 반환하는지 확인한다.
4. 두 방식 중 어떤 방식이 더 빠를 것으로 예상하는지 그 이유와 함께 정리한다.
5. 아래 성능 측정 조건에 따라 두 함수의 실행 시간을 측정하고, 실험 결과를 Spatial Locality와 Cache Line의 관점에서 해석한다.

#### Part B. Analyze the Effect of Data Size

Part A에서 작성한 프로그램을 활용하여 배열의 크기에 따른 성능 변화를 관찰한다.

| Array Size | Memory Usage (4-byte integer) |
| --- | ---: |
| 64 × 64 | 16 KiB |
| 512 × 512 | 1 MiB |
| 1024 × 1024 | 4 MiB |
| 4096 × 4096 | 64 MiB |

1. 배열 크기를 변경하며 두 접근 방식의 실행 시간을 각각 측정한다. Part A의 측정 결과는 재사용해도 된다.
2. 다음과 같은 형태로 결과를 정리한다.

   | Array Size | Row-wise Time (ms) | Column-wise Time (ms) | Speedup |
   | --- | --- | --- | --- |
   | 64 × 64 | | | |
   | 512 × 512 | | | |
   | 1024 × 1024 | | | |
   | 4096 × 4096 | | | |

   `Speedup = Column-wise Time / Row-wise Time`

3. 배열의 크기에 따라 각 방식의 실행 시간과 두 방식의 성능 차이가 어떻게 변화하는지 관찰한다.
4. 학습한 Cache 및 Locality 개념을 바탕으로 실험 결과를 해석한다.

실행 환경에 따라 배열 크기는 조정할 수 있다. 특정 성능 향상 수치를 달성하거나 배열 크기에 따른 일정한 성능 변화 패턴을 얻을 필요는 없다.

#### Performance Measurement Guidelines

- 두 접근 방식에 동일한 입력 데이터와 컴파일 최적화 옵션을 사용한다.
- 메모리 할당, 배열 초기화 및 결과 출력에 걸리는 시간은 측정에서 제외한다.
- 두 방식 모두 워밍업 후 각각 최소 10회 측정하고, 가능하면 측정 순서를 번갈아 가며 실행한다.
- 각 조건에서 측정한 실행 시간의 중앙값(Median)을 사용한다.
- 계산 결과를 출력하거나 검증하여 컴파일러 최적화에 의해 측정할 연산이 제거되지 않도록 주의한다.
- 측정에는 C++의 `std::chrono::steady_clock` 또는 이에 준하는 단조 증가 시간 측정 방법을 사용한다.

별도의 Cache Miss 측정 도구는 사용하지 않아도 된다. 실행 시간만으로 실제 Cache Hit/Miss 횟수나 성능 차이의 원인을 단정할 수 없다는 점에 유의한다.

### Discussion Questions

보고서에는 다음 질문에 대한 답변을 간단히 포함한다.

1. Memory Hierarchy는 왜 필요하며, CPU Cache와 Main Memory는 용량 및 접근 속도 측면에서 어떤 차이가 있는가?
2. Cache Line(Cache Block)이란 무엇이며, Cache Hit와 Cache Miss는 어떤 차이가 있는가?
3. Temporal Locality와 Spatial Locality란 무엇인가?
4. Row-wise Traversal과 Column-wise Traversal의 성능이 달라질 수 있는 이유는 무엇인가?

## Deliverables

- 실습 소스코드 (예: `src/cache_traversal.cpp`)
- [Weekly Report](../../templates/weekly-report.md)를 활용한 `report.md`
  - 실행 환경(CPU, OS, 컴파일러 버전 및 최적화 옵션)과 실행 방법
  - 두 접근 방식의 계산 결과 및 기능 정확성 확인
  - 배열 크기별 실행 시간과 Speedup 비교 표
  - 실험 결과에 대한 해석 및 Discussion Questions에 대한 답변

보고서는 간결하게 작성하며, 별도의 그래프 생성이나 추가 최적화 기법 구현은 요구하지 않는다.

## Submission

최상위 README의 [Submission Guidelines](../../README.md#submission-guidelines)에 따라 `submission/week02` 브랜치에서 실습을 진행하고 Pull Request를 제출한다.