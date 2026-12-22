# Game Engine Fundamentals and Performance Engineering

게임 엔진 프로그래머 Co-op 사전교육

- **교육 기간:** 2026.12.28 – 2027.02.27 (교육·실습 8주 + 최종 발표 및 정리)
- **교육 방식:** 주차별 자기주도 학습, 실습 과제, Pull Request 제출, 주간 점검 및 최종 발표
- **실습 환경:** C/C++, C# 및 Unity (Unity 버전과 실행 환경은 첫 주에 확정)

## Learning Objectives

- 게임 엔진의 동작과 성능에 영향을 미치는 운영체제, 컴퓨터구조 및 C# 런타임 원리를 이해한다.
- Unity에서 발생하는 CPU, GPU 및 메모리 성능 문제를 측정하고 개선한다.
- 동일한 조건에서 성능을 반복 측정하고, 최적화 전후의 결과 및 기능 정확성을 검증한다.
- Unity의 리소스·빌드 파이프라인을 이해하고, 반복적인 개발 작업을 지원하는 작은 Editor Tool을 구현한다.

## Schedule

| Week | Period | Topic | Key Assignment |
| --- | --- | --- | --- |
| 1 | 12/28–01/03 | OS: Memory Management | 가상 메모리, Paging, 메모리 할당 및 접근 실험 |
| 2 | 01/04–01/10 | Computer Architecture | Cache와 데이터 배치에 따른 성능 비교 |
| 3 | 01/11–01/17 | OS: Concurrency | Thread, 동기화 및 병렬 처리의 성능 비교 |
| 4 | 01/18–01/24 | C# & Unity Runtime | Value/Reference Type, GC, 객체 생명주기 및 비동기 처리 분석 |
| 5 | 01/25–01/31 | Performance Profiling | Unity Profiler 및 Memory Profiler를 활용한 병목 분석과 반복 측정 |
| 6 | 02/01–02/07 | Asset & Build Pipeline | AssetBundle 로딩, 자원 해제 및 빌드 과정 분석 |
| 7 | 02/08–02/14 | Unity Editor Extension | 작은 Editor Tool 구현 및 검증 |
| 8 | 02/15–02/21 | Mobile Graphics Optimization | Draw Call, Batching, Shader, Texture Compression 및 Frame 분석 |
| Final | 02/22–02/27 | Final Presentation & Wrap-up | 8주간의 학습 및 실습 결과 발표와 질의응답 |

세부 학습 목표, 참고자료, 과제 요구사항 및 완료 기준은 각 주차의 README에 순차적으로 공개한다. 일정 및 과제 범위는 학습 진행 상황과 실습 환경에 따라 조정할 수 있다.

## Repository Structure

```text
game-engine-training/
├── README.md
├── weeks/
│   ├── week01-os-memory/
│   ├── week02-computer-architecture/
│   ├── week03-os-concurrency/
│   ├── week04-csharp-unity-runtime/
│   ├── week05-performance-profiling/
│   ├── week06-asset-build-pipeline/
│   ├── week07-editor-extension/
│   └── week08-mobile-graphics/
├── final-presentation/            # 최종 발표 자료
├── project/                       # 후반 주차에 재사용할 Unity 실험 프로젝트
└── templates/
    └── weekly-report.md
```

각 주차 디렉터리는 아래 구조를 기본으로 사용한다. 실습에 필요한 파일과 디렉터리만 추가해도 된다.

```text
weekXX-topic/
├── README.md                      # 학습 목표, 참고자료 및 과제 안내
├── report.md                      # 학습 및 실험 결과
├── src/                           # 주차별 독립 실습 코드 (필요한 경우)
└── results/                       # 측정값, 로그 및 분석 자료 (필요한 경우)
```

Unity 실습은 가능하면 하나의 `project/`를 활용한다. 독립 실습 코드를 제출하거나 기존 개인 프로젝트의 일부를 활용하는 것도 가능하다. 생성된 캐시, 빌드 결과물 및 대용량 바이너리는 저장소에 포함하지 않는다.

## Weekly Workflow

1. **Assignment:** 해당 주차의 학습 목표, 참고자료 및 과제를 확인한다.
2. **Self-study:** 지정 자료를 활용해 핵심 개념을 학습하고 필요한 추가 자료를 조사한다.
3. **Practice:** 과제를 수행하고 코드와 실험 결과를 정리한다.
4. **Submission:** 주간 점검 전에 Pull Request를 제출한다.
5. **Review:** 학습 내용과 실험 결과를 설명하고, 질의응답 및 코드 리뷰를 진행한다.
6. **Revision:** 필요한 경우 피드백을 반영한 후 다음 주차로 진행한다.

## Submission Guidelines

- 최신 `main`에서 주차별 브랜치(예: `submission/week01`)를 생성한다.
- 해당 주차의 `report.md`, 실습 코드 및 필요한 결과 자료를 커밋한다.
- `main`을 대상으로 Pull Request를 제출한다. PR 제목 예시는 `[Week 01] OS: Memory Management`이다.
- 별도 안내가 없는 경우 주간 점검 전날까지 제출한다. 정확한 점검 일정은 사전에 협의한다.
- 코드와 실험 결과는 다른 사람이 동일한 조건에서 재현할 수 있도록 실행 방법 및 환경을 명시한다.

## Weekly Report

보고서는 간결하게 작성한다(권장 분량: 1–2페이지 또는 이에 준하는 Markdown).

```markdown
# Week XX Report

## 1. Key Concepts
- 핵심 개념 및 참고자료

## 2. Implementation
- 구현 내용과 기술 선택의 이유

## 3. Experiment
- 가설
- 환경 및 재현 방법
- 비교 조건과 측정 지표

## 4. Results and Analysis
- 결과 및 해석
- 한계 또는 예외 상황

## 5. Questions
- 이해가 부족하거나 추가 논의가 필요한 내용
```

측정이 필요한 과제에서는 가능하면 동일한 환경과 입력에서 반복 실행하고, 워밍업 여부와 측정 횟수를 기록한다. 성능 개선뿐 아니라 기능의 정확성이 유지되는지도 확인한다.

## Weekly Review

주간 점검은 과제 제출물을 기반으로 진행하며, 약 40분을 기준으로 한다.

| Duration | Activity |
| --- | --- |
| 10 min | 핵심 개념 설명 |
| 10 min | 코드 및 실험 결과 시연 |
| 15 min | 질의응답 및 피드백 |
| 5 min | 다음 주 학습 목표 확인 |

## Final Presentation

8주차까지 모든 교육·실습 과제를 마무리한다. 마지막 주에는 별도의 신규 실습이나 구현 과제를 부여하지 않고, 기존 교육 결과를 바탕으로 최종 발표와 질의응답을 진행한다.

| Date | Activity |
| --- | --- |
| 02/21까지 | 8주차 과제 제출 및 교육·실습 완료 |
| 02/22–02/24 중 협의 | 최종 발표 및 질의응답 |

발표는 15–20분과 질의응답 약 10분을 기준으로 하며 아래 내용을 포함한다.

- 8주간 학습한 핵심 개념과 주요 실습 성과
- 대표 성능 분석 실험의 문제, 가설, 실험 방법 및 개선 전후 비교
- 교육을 통해 보완한 역량과 남은 한계 또는 향후 학습 계획

## AI Usage Policy

AI 코딩 도구는 학습 및 구현에 활용할 수 있다. 다만 생성된 코드와 설명은 직접 검증해야 하며, 제출한 코드의 동작 원리, 선택 이유, 테스트 방법 및 한계점을 본인이 설명할 수 있어야 한다. AI 출력을 검증 없이 제출하지 않는다.
