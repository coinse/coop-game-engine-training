# Game Engine Fundamentals and Performance Engineering

게임 엔진 프로그래머 Co-op 사전교육

- **교육 기간:** 2026.12.28 – 2027.02.27 (교육·실습 8주 + 최종 발표 및 정리)
- **교육 방식:** 주차별 자기주도 학습, 실습 과제, Pull Request 제출, 주간 점검 및 최종 발표
- **실습 환경:** C/C++, C#, Unity 6 (세부 버전 및 실행 환경은 첫 주에 확정)

## Learning Objectives

- 게임 엔진의 동작과 성능에 영향을 미치는 운영체제, 컴퓨터구조 및 C# 런타임 원리를 이해한다.
- Unity Profiler, Memory Profiler 및 RenderDoc을 활용하여 CPU, 메모리 및 그래픽스 렌더링을 분석한다.
- 동일한 조건에서 성능을 반복 측정하고, 최적화 전후의 결과 및 기능 정확성을 검증한다.
- Unity의 리소스·빌드 파이프라인을 이해하고, 반복적인 개발 작업을 지원하는 작은 Editor Tool을 구현한다.
- 모바일 그래픽스의 기본 원리인 Draw Call, Batching, Shader 및 Texture Compression을 이해한다.

## Schedule

| Week | Period | Topic | Learning Focus |
| --- | --- | --- | --- |
| [1](weeks/week01-os-memory/README.md) | 12/28–01/03 | OS: Memory Management | 프로세스 주소 공간, 가상 메모리, Paging 및 Page Table의 이해 |
| [2](weeks/week02-computer-architecture/README.md) | 01/04–01/10 | Computer Architecture | 메모리 계층, CPU Cache, Cache Line 및 Locality의 이해 |
| [3](weeks/week03-os-concurrency/README.md) | 01/11–01/17 | OS: Concurrency | Thread, Race Condition, Mutex 및 동기화의 이해 |
| [4](weeks/week04-csharp-unity-runtime/README.md) | 01/18–01/24 | C# & Unity Runtime | Value/Reference Type, GC, 메모리 할당과 재사용, Unity Lifecycle 및 async/await의 이해 |
| [5](weeks/week05-performance-profiling/README.md) | 01/25–01/31 | Performance Profiling | Unity Profiler 및 Memory Profiler를 활용한 CPU 성능, 메모리 할당 및 객체 생명주기 분석 |
| [6](weeks/week06-asset-build-pipeline/README.md) | 02/01–02/07 | Asset & Build Pipeline | AssetBundle, 리소스 로딩 및 해제, Unity Build Pipeline의 이해 |
| [7](weeks/week07-editor-extension/README.md) | 02/08–02/14 | Unity Editor Extension | EditorWindow, Custom Inspector 및 AssetPostprocessor의 역할과 활용 방법 학습 |
| [8](weeks/week08-mobile-graphics/README.md) | 02/15–02/21 | Mobile Graphics Optimization | Draw Call, Batching, Shader 및 Texture Compression의 이해와 RenderDoc을 활용한 프레임 분석 |
| [Final](#final-presentation) | 02/22–02/27 | Final Presentation & Wrap-up | 8주간의 학습 및 실습 결과 발표와 정리 |

1–3주차에는 CS 기초 개념을 독립 실습 프로그램으로 학습한다. 4주차에는 Robot Assault라는 간단한 3D 게임을 직접 구현하고, 5–8주차에는 동일한 프로젝트를 활용해 성능 분석, 리소스 관리, Editor 확장 및 그래픽스 최적화를 실습한다. 게임 자체의 완성도보다는 동작 원리의 이해와 기능 정확성 및 실험 결과 분석에 집중한다.

세부 학습 목표, 참고자료, 과제 요구사항 및 제출 항목은 각 주차의 README를 참고한다. 일정 및 과제 범위는 학습 진행 상황과 실습 환경에 따라 조정할 수 있다.

Unity 실습은 데스크톱 환경을 기준으로 진행하며 실제 모바일 및 콘솔 빌드는 요구하지 않는다. RenderDoc 실습은 Windows 환경을 기준으로 하며, macOS 및 Metal은 공식 지원 대상이 아니므로 지원 환경을 사용할 수 없는 경우 지도자와 사전에 협의한다.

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
├── project/                       # Week 04–08 공통 Unity 프로젝트 (Robot Assault)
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

- 1–3주차의 실습 코드는 각 주차의 `src/`에 작성한다.
- 4주차에는 Robot Assault Unity 프로젝트를 `project/`에 생성하고, 5–8주차에는 동일한 프로젝트를 수정 및 확장한다.
- Unity 프로젝트의 재현에 필요한 `Assets/`(메타 파일 포함), `Packages/`, `ProjectSettings/` 및 빌드 스크립트 등을 포함한다.
- 생성된 캐시, AssetBundle 바이너리, 빌드 결과물 및 대용량 프로파일링 파일은 저장소에 포함하지 않는다.

## Weekly Workflow

1. **Assignment:** 해당 주차의 학습 목표, 참고자료 및 과제를 확인한다.
2. **Self-study:** 지정 자료를 활용해 핵심 개념을 학습하고 필요한 추가 자료를 조사한다.
3. **Practice:** 과제를 수행하고 코드와 실험 결과를 정리한다.
4. **Submission:** 주간 점검 24시간 전에 Pull Request를 제출한다.
5. **Review:** 학습 내용과 실험 결과를 설명하고, 질의응답 및 코드 리뷰를 진행한다.
6. **Revision & Merge:** 필요한 경우 피드백을 반영한다. 리뷰가 완료된 Pull Request를 `main`에 Merge한 후 다음 주차로 진행한다.

## Submission Guidelines

- 최신 `main`에서 주차별 브랜치(예: `submission/week01`)를 생성한다.
- 해당 주차의 `report.md`, 실습 코드 및 필요한 결과 자료를 커밋한다. 4–8주차에는 `project/`의 변경 사항도 포함한다.
- `main`을 대상으로 Pull Request를 제출한다. PR 제목 예시는 `[Week 01] OS: Memory Management`이다.
- 별도 안내가 없는 경우 주간 점검 전날까지 제출한다. 정확한 점검 일정은 사전에 협의한다.
- 코드와 실험 결과는 다른 사람이 동일한 조건에서 재현할 수 있도록 실행 방법 및 환경을 명시한다.

## Weekly Report

[Weekly Report Template](templates/weekly-report.md)을 활용하여 각 주차의 `report.md`를 작성한다. 보고서는 학습한 핵심 개념, 구현 내용, 실험 결과 및 결과에 대한 해석을 중심으로 간결하게 작성한다.

- 별도의 분량 제한은 두지 않으며, 주차별 실습의 범위와 결과에 따라 자유롭게 작성한다.
- 각 주차 README의 Deliverables에 명시된 항목을 포함한다.
- 실험 결과는 필요한 경우 표, 그래프, 스크린샷 또는 로그를 활용하여 정리한다.
- 실습 내용에 해당하지 않는 보고서 항목은 생략할 수 있다.
- 학습 자료의 내용을 반복하기보다는 직접 구현하고 관찰한 결과에 집중한다.

보고서의 기본 구성은 다음과 같다.

| Section | Description |
| --- | --- |
| Key Concepts | 핵심 학습 개념 및 참고자료 |
| Implementation | 구현 내용과 기술 선택의 이유 |
| Experiment | 가설, 실험 환경, 재현 절차 및 측정 지표 (해당되는 경우) |
| Results and Analysis | 관찰 또는 측정 결과, 해석, 기능 확인 및 한계 |
| Discussion Questions | 해당 주차 README에 제시된 질문에 대한 답변 |
| Questions | 추가로 이해하고 싶거나 주간 점검 중 논의할 내용 |

측정이 필요한 과제에서는 동일한 환경과 입력에서 반복 실행하고, 워밍업 여부와 측정 횟수를 기록한다. 성능 개선뿐 아니라 기능의 정확성이 유지되는지도 확인한다. 예상한 성능 향상이 나타나지 않더라도 실제 결과와 그 원인 또는 실험의 한계를 정리한다.

## Weekly Review

주간 점검은 과제 제출물을 기반으로 진행하며, 약 40분을 기준으로 한다.

| Duration | Activity |
| --- | --- |
| 5 min | 핵심 개념 설명 |
| 15 min | 주요 구현 내용 및 실험 결과 시연 |
| 15 min | 질의응답 및 피드백 |
| 5 min | 다음 주 학습 목표 확인 |

모든 코드를 상세히 설명하기보다는 주요 설계 선택, 실험 방법, 결과 및 이해가 어려웠던 부분을 중심으로 논의한다.

## Final Presentation

8주차까지 모든 교육·실습 과제를 마무리한다. 마지막 주에는 별도의 신규 실습이나 구현 과제를 부여하지 않고, 기존 교육 결과를 바탕으로 최종 발표와 질의응답을 진행한다.

| Date | Activity |
| --- | --- |
| 02/21까지 | 8주차 과제 제출 및 교육·실습 완료 |
| 02/22–02/24 중 협의 | 최종 발표 및 질의응답 |

발표는 15–20분과 질의응답 약 10분을 기준으로 하며 아래 내용을 포함한다.

- 8주간 학습한 핵심 개념과 주요 실습 성과
- Robot Assault의 주요 기능과 프로젝트의 발전 과정
- 대표 성능 분석 실험의 문제, 가설, 실험 방법 및 개선 전후 비교
- 교육을 통해 보완한 역량과 남은 한계 또는 향후 학습 계획

발표 자료는 `final-presentation/`에 정리한다. 모든 주차의 실습 내용을 상세히 발표하기보다는 대표적인 결과와 학습한 내용을 중심으로 설명한다.

## AI Usage Policy

AI 코딩 도구는 학습 및 구현에 활용할 수 있다. 다만 생성된 코드와 설명은 직접 검증해야 하며, 제출한 코드의 동작 원리, 선택 이유, 테스트 방법 및 한계점을 본인이 설명할 수 있어야 한다. AI 출력을 검증 없이 제출하지 않는다.
