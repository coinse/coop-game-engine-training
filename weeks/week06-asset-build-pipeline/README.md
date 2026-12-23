# Week 06 — Asset & Build Pipeline

- **Period:** 2027.02.01 – 2027.02.07
- **Topic:** AssetBundles, Runtime Resource Loading, Build Pipeline
- **Environment:** C#, Unity 6, Robot Assault (Week 04–05)

## Learning Objectives

- AssetBundle의 개념과 사용 목적을 이해한다.
- AssetBundle을 생성하고 Runtime에서 필요한 리소스를 로딩한다.
- 리소스 로딩 및 해제 시점과 객체의 생명주기 사이의 관계를 이해한다.
- Unity의 Build Target 및 Build Profile의 역할을 이해한다.
- Unity 프로젝트를 Standalone Player로 빌드하고 기능의 정확성을 확인한다.

## Study Materials

### Required Reading

| Material | Section | Key Concepts |
| --- | --- | --- |
| [Introduction to AssetBundles](https://docs.unity3d.com/6000.0/Documentation/Manual/AssetBundlesIntro.html) | AssetBundle의 기본 개념 및 사용 목적 | AssetBundle, Asset Management |
| [Build Assets into AssetBundles](https://docs.unity3d.com/6000.0/Documentation/Manual/AssetBundles-Building.html) | AssetBundle build script, Changing target platform | `BuildPipeline.BuildAssetBundles()`, Build Target |
| [Loading Assets from AssetBundles](https://docs.unity3d.com/6000.0/Documentation/Manual/AssetBundles-Native.html) | Loading AssetBundles, Loading assets, Recommended unload strategies | Runtime Loading, Resource Unloading |
| [Include Additional Files in a Build](https://docs.unity3d.com/6000.0/Documentation/Manual/StreamingAssets.html) | 본문, Accessing streaming assets | StreamingAssets, 파일 경로 |
| [Introduction to Build Profiles](https://docs.unity3d.com/6000.0/Documentation/Manual/build-profiles.html) | 본문 | Build Profile, Scene 설정 |
| [Introduction to Building](https://docs.unity.com/en-us/engine/6000.0/manual/building-and-publishing/building-introduction) | Build modes | Development Build, Release Build |

### Programming References

- [AssetBundle.Unload](https://docs.unity3d.com/6000.0/Documentation/ScriptReference/AssetBundle.Unload.html)
- [Create and Manage Build Profiles](https://docs.unity.com/en-us/engine/6000.0/manual/building-and-publishing/build-settings/create-build-profile)

이번 주차는 AssetBundle의 생성, 로딩, 해제 및 Standalone Player 빌드 과정에 집중한다. Addressables, 원격 리소스 다운로드, 복잡한 AssetBundle 의존성 관리, 비동기 스트리밍 시스템은 필수 학습 범위에 포함하지 않는다.

## Assignment: Robot Assault Asset & Build Pipeline

기존 Robot Assault에서 Stage별 로봇을 생성하는 방식을 AssetBundle 기반의 Runtime Loading 방식으로 변경한다. 이후 Unity Editor 외부에서 실행 가능한 Player를 빌드하여 기존 게임 기능이 동일하게 동작하는지 확인한다.

### Task 1. AssetBundle Creation and Resource Loading

#### Part A. Create AssetBundles

Stage별로 사용할 로봇 Prefab을 구성하고 AssetBundle 파일을 생성한다. 로봇의 형태, 이동 방식 및 게임 규칙을 새로 개발할 필요는 없다. 기존 Prefab을 재사용하고 Material의 색상을 변경하는 정도로 Stage별 로봇을 구분할 수 있도록 한다.

다음은 AssetBundle 구성 예시이다.

| Stage | Robot Prefab | AssetBundle Name |
| --- | --- | --- |
| 1 | Basic Robot | stage01 |
| 2 | Defense Robot | stage02 |
| 3 | Heavy Robot | stage03 |

1. 각 Stage에서 사용할 로봇 Prefab을 준비하고 AssetBundle 이름을 지정한다.
2. 공식 문서의 AssetBundle build script 예제를 참고하여 `BuildPipeline.BuildAssetBundles()`를 사용하는 간단한 빌드 스크립트를 작성한다. 스크립트는 `Assets/Editor/` 아래에 배치한다.
3. 자신의 데스크톱 실행 환경에 맞는 Build Target을 설정하고 AssetBundle 파일을 생성한다.
4. 생성된 AssetBundle의 이름, 저장 경로 및 Build Target을 기록한다.

AssetBundle 간의 별도 의존성 관리 시스템은 구현하지 않는다. 각 로봇 Prefab에 필요한 리소스는 해당 Bundle에서 사용할 수 있도록 구성한다.

#### Part B. Runtime Loading and Unloading

생성한 AssetBundle을 기존 Stage 전환 과정에서 로딩하고 해제하는 구조를 구현한다.

```text
Stage Start
    ↓
Load Stage AssetBundle
    ↓
Load Robot Prefab
    ↓
Instantiate Robots
    ↓
Stage Clear
    ↓
Destroy Previous Stage Robots
    ↓
Unload Unused AssetBundle
    ↓
Next Stage
```

1. 생성된 AssetBundle 파일을 `Assets/StreamingAssets/AssetBundles/`에 배치하고 `Application.streamingAssetsPath`를 사용하여 파일 경로를 구성한다. 빌드 스크립트에서 해당 위치에 바로 생성해도 된다.
2. Stage 시작 시 `AssetBundle.LoadFromFile()`을 사용하여 해당 AssetBundle을 로딩한다.
3. `LoadAsset<GameObject>()`를 통해 로봇 Prefab을 로딩하고, 기존 로봇 생성 로직으로 GameObject를 생성한다. Stage에서 사용하는 로봇 Prefab은 Inspector의 직접 참조가 아닌 AssetBundle에서 가져오도록 한다.
4. Stage 종료 시 이전 Stage의 로봇 객체와 관련 참조를 정리한다. 이전 Stage의 로봇을 비활성화하는 방식으로 구현했다면 Stage 전환 시에는 더 이상 필요하지 않은 객체를 제거한다.
5. 이전 객체의 제거가 완료되고 해당 Bundle의 리소스를 사용하는 객체가 없는 시점에 `AssetBundle.Unload(true)`를 사용하여 Bundle을 해제한다. 이후 다음 Stage의 리소스를 로딩한다.
6. 각 Stage에서 로딩 및 해제한 AssetBundle의 이름을 로그로 확인하고, 로봇 생성, 공격, 재장전, Radar 및 Stage 전환이 기존과 동일하게 동작하는지 확인한다.

| Stage | Loaded AssetBundle | Robot Count | Previous Bundle Unloaded? |
| --- | --- | ---: | --- |
| 1 | | | N/A |
| 2 | | | |
| 3 | | | |

마지막 Stage가 종료되었을 때도 더 이상 사용하지 않는 Bundle을 정리한다. `Unload(true)`와 `Unload(false)`의 차이를 학습하고 사용한 리소스 해제 방식의 선택 이유를 설명한다.

이번 실습에서는 동기 로딩 방식만 구현해도 된다. 별도의 성능 측정이나 새로운 리소스 관리 시스템 구현은 요구하지 않는다.

### Task 2. Build Pipeline: Standalone Player Build

Task 1에서 구현한 Robot Assault를 Standalone Player로 빌드하고 Unity Editor 외부에서 실행한다.

#### Part A. Build Configuration

1. AssetBundle이 `Assets/StreamingAssets/AssetBundles/`에 생성되어 있는지 확인한다.
2. `File > Build Profiles`에서 자신의 운영체제에 맞는 데스크톱 Build Target을 선택한다.
3. 시작 Scene이 빌드 대상 Scene 목록에 포함되어 있는지 확인한다.
4. AssetBundle의 Build Target과 Player의 Build Target을 동일하게 설정한다.
5. Development Build 또는 Release Build 중 하나를 생성하고, 선택한 Build 설정 및 출력 경로를 기록한다.

#### Part B. Standalone Execution and Validation

생성한 Player를 Unity Editor 외부에서 직접 실행하여 다음 기능을 확인한다. Runtime 로딩 코드가 Editor 전용 API나 개발 환경의 절대 경로에 의존하지 않도록 한다.

| Feature | Unity Editor | Standalone Player |
| --- | --- | --- |
| 게임 실행 | | |
| Stage별 AssetBundle 로딩 | | |
| 로봇 생성 및 정상적인 표시 | | |
| 공격 및 재장전 | | |
| Radar 탐색 | | |
| Stage 전환 및 AssetBundle 해제 | | |

AssetBundle 빌드부터 Player 실행까지의 절차를 다른 사람이 재현할 수 있도록 정리한다. 별도의 모바일 및 콘솔 빌드, 빌드 자동화 시스템 또는 배포 시스템은 요구하지 않는다.

### Discussion Questions

보고서에는 다음 질문에 대한 답변을 간단히 포함한다.

1. AssetBundle이란 무엇이며, Prefab을 직접 참조하는 방식과 AssetBundle을 통한 Runtime Loading 방식은 어떻게 다른가?
2. `AssetBundle.LoadFromFile()`과 `LoadAsset()`은 각각 어떤 역할을 수행하는가?
3. `Unload(true)`와 `Unload(false)`의 차이는 무엇이며, 리소스를 해제하기 전에 해당 리소스의 사용 여부를 확인해야 하는 이유는 무엇인가?
4. StreamingAssets는 어떤 역할을 하며, `Application.streamingAssetsPath`를 사용하는 이유는 무엇인가?
5. AssetBundle과 Player의 Build Target을 동일하게 설정하는 이유는 무엇인가?
6. Development Build와 Release Build의 차이는 무엇인가?

## Deliverables

- AssetBundle 로딩 및 해제 기능을 적용한 Unity 프로젝트 (`project/`)
  - 로봇 Prefab 및 관련 리소스, AssetBundle 설정, 빌드 스크립트
  - Runtime Loading 코드 및 Build Profile 등 빌드에 필요한 설정
- [Weekly Report](../../templates/weekly-report.md)를 활용한 `report.md`
  - Unity 버전, 운영체제 및 Build Target
  - AssetBundle 구성 및 생성 방법
  - Stage별 로딩 및 해제 결과
  - Standalone Player의 빌드 및 실행 절차
  - Editor와 Standalone Player의 기능 확인 결과 및 대표 실행 화면
  - Discussion Questions에 대한 답변

생성된 AssetBundle 바이너리와 Player 빌드 결과물은 저장소에 포함하지 않는다. 대신 소스 에셋과 빌드 스크립트 및 재현 절차를 제출한다. 새로 저장소를 Clone한 환경에서는 AssetBundle을 다시 생성한 후 게임을 실행할 수 있도록 한다.

## Submission

최상위 README의 [Submission Guidelines](../../README.md#submission-guidelines)에 따라 `submission/week06` 브랜치에서 실습을 진행하고 Pull Request를 제출한다.
