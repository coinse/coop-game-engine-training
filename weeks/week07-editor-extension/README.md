# Week 07 — Unity Editor Extension

- **Period:** 2027.02.08 – 2027.02.14
- **Topic:** EditorWindow, Custom Inspector, AssetPostprocessor
- **Environment:** C#, Unity 6, Robot Assault (Week 04–06)

## Learning Objectives

- Unity Editor에서 실행되는 코드와 Runtime에서 실행되는 코드의 차이를 이해한다.
- EditorWindow를 이용하여 사용자 정의 개발 도구를 제작한다.
- Custom Inspector를 활용하여 데이터를 편집하고 유효성을 검사한다.
- AssetPostprocessor를 활용하여 에셋 Import 과정에서 설정 누락을 자동으로 검사한다.

## Study Materials

### Required Reading

| Material | Section | Key Concepts |
| --- | --- | --- |
| [Introduction to ScriptableObject](https://docs.unity.com/en-us/engine/6000.0/manual/scripting/get-started/fundamental-unity-types/scriptable-object/class-scriptable-object) | 기본 개념 및 사용 예시 | ScriptableObject, 데이터와 게임 로직 분리 |
| [EditorWindow](https://docs.unity3d.com/6000.0/Documentation/ScriptReference/EditorWindow.html) | Remarks, 사용 예시 | EditorWindow, MenuItem |
| [Editor.OnInspectorGUI](https://docs.unity3d.com/6000.0/Documentation/ScriptReference/Editor.OnInspectorGUI.html) | 본문 및 사용 예시 | Custom Inspector |
| [AssetPostprocessor.OnPostprocessAllAssets](https://docs.unity3d.com/6000.0/Documentation/ScriptReference/AssetPostprocessor.OnPostprocessAllAssets.html) | 본문 및 사용 예시 | Asset Import Callback, 자동 검사 |

### Programming References

- [Editor.DrawDefaultInspector](https://docs.unity3d.com/6000.0/Documentation/ScriptReference/Editor.DrawDefaultInspector.html)
- [EditorGUILayout.HelpBox](https://docs.unity3d.com/6000.0/Documentation/ScriptReference/EditorGUILayout.HelpBox.html)
- [AssetDatabase.FindAssets](https://docs.unity3d.com/6000.0/Documentation/ScriptReference/AssetDatabase.FindAssets.html)
- [AssetImporter.GetAtPath](https://docs.unity3d.com/6000.0/Documentation/ScriptReference/AssetImporter.GetAtPath.html)
- [AssetImporter.assetBundleName](https://docs.unity3d.com/6000.0/Documentation/ScriptReference/AssetImporter-assetBundleName.html)

이번 주차는 Unity Editor 확장 기술의 역할과 기본 사용 방법을 이해하는 데 집중한다. IMGUI의 `OnGUI()` 및 `OnInspectorGUI()`를 사용해도 충분하며, 복잡한 UI 제작이나 별도의 UI Toolkit 학습은 요구하지 않는다.

## Assignment: Robot Assault Stage Management Tool

기존 Robot Assault의 Stage 설정을 Unity Editor에서 확인하고 수정할 수 있는 간단한 개발 도구를 구현한다. EditorWindow, Custom Inspector, AssetPostprocessor를 하나의 Stage 관리 도구에 활용한다.

### Task 1. Stage Management Tool

#### Part A. Stage Configuration

`ScriptableObject`를 사용하여 Stage 설정을 저장하는 `StageConfig`를 구성한다. 기존에 동일한 역할의 데이터 에셋이 있다면 이를 재사용해도 된다.

| Field | Description |
| --- | --- |
| Stage ID | Stage 번호 |
| Robot Count | 생성할 로봇 수 |
| Initial HP | 로봇 초기 체력 또는 체력 목록 |
| AssetBundle Name | 6주차에서 설정한 AssetBundle 이름 |
| Prefab Name | AssetBundle에서 로딩할 로봇 Prefab 이름 |

1. 기존 Stage 구성에 맞는 3개의 Stage 설정 에셋을 준비한다.
2. 기존 Stage Manager가 설정 에셋을 참조하여 로봇 수, HP 및 AssetBundle 로딩 정보를 사용하도록 수정한다.
3. 정상적인 설정값을 변경한 후 Play Mode를 실행하여 변경 사항이 실제 게임에 반영되는지 확인한다.

기존 게임 규칙과 Stage 전환 방식은 유지한다. Runtime에서는 UnityEditor 전용 API를 사용하지 않고 필요한 설정 에셋을 참조하여 사용한다.

#### Part B. Custom Inspector

StageConfig의 설정값을 편집하고 잘못된 값을 확인할 수 있도록 Custom Inspector를 구현한다.

1. `CustomEditor`와 `OnInspectorGUI()`를 사용하여 StageConfig의 Inspector를 확장한다.
2. 기존 Inspector의 입력 기능을 이용하여 Stage 설정값을 수정할 수 있도록 한다. `DrawDefaultInspector()`를 사용해도 된다.
3. Robot Count가 0 이하이거나 Initial HP에 0 이하의 값이 포함된 경우 `EditorGUILayout.HelpBox()` 등을 사용하여 경고를 표시한다.
4. 정상적인 값과 잘못된 값을 각각 입력하여 경고가 올바르게 표시되는지 확인한다.

#### Part C. EditorWindow

프로젝트의 전체 Stage 설정을 한 화면에서 확인할 수 있는 간단한 EditorWindow를 구현한다.

1. `MenuItem` 등을 통해 Unity Editor 메뉴에서 Stage Manager Window를 열 수 있도록 한다.
2. 프로젝트에서 StageConfig 에셋을 조회한다. `AssetDatabase.FindAssets()` 또는 기존 Stage Manager의 설정 에셋 목록을 활용할 수 있다.
3. 각 Stage의 주요 설정 정보를 목록 또는 표 형태로 표시한다.
4. StageConfig를 수정한 이후 Window를 다시 열거나 새로고침하여 변경된 값이 정확히 표시되는지 확인한다.

화면에 표시할 정보의 예시는 다음과 같다.

| Stage ID | Robot Count | Initial HP | AssetBundle Name |
| --- | ---: | --- | --- |
| 1 | 6 | 50 또는 100 | stage01 |
| 2 | 9 | 100 | stage02 |
| 3 | 12 | 100 또는 150 | stage03 |

복잡한 UI, EditorWindow에서의 데이터 편집 및 전체 Stage에 대한 일괄 검증 기능은 요구하지 않는다.

#### Part D. AssetPostprocessor

로봇 Prefab을 Import하는 과정에서 6주차 AssetBundle 설정이 누락되었는지 확인하는 기능을 구현한다.

1. `AssetPostprocessor.OnPostprocessAllAssets()`를 구현한다.
2. Import 또는 Reimport된 에셋 중 로봇 Prefab을 저장하는 지정된 폴더의 `.prefab` 파일만 검사한다.
3. `AssetImporter.GetAtPath()` 및 `assetBundleName`을 사용하여 AssetBundle 이름이 비어 있는지 확인하고, 설정이 누락된 Prefab에 대해서만 경고를 출력한다.
4. AssetBundle 이름이 정상적으로 지정된 경우와 누락된 경우를 각각 Reimport하여 결과를 비교한다. 로봇과 무관한 에셋은 검사 대상에서 제외되는지 확인한다.

AssetBundle 이름을 자동으로 수정하거나 빌드를 실행하는 기능은 요구하지 않는다. Import 중 불필요한 추가 Import를 발생시키지 않도록 검사와 경고 출력만 수행한다.

### Functional Validation

다음과 같은 테스트를 통해 구현한 도구의 동작을 확인하고 결과를 정리한다.

| Feature | Test Case | Expected Result | Actual Result |
| --- | --- | --- | --- |
| StageConfig | Stage 2의 Robot Count 변경 후 게임 실행 | 변경된 로봇 수로 게임 실행 | |
| Custom Inspector | 정상적인 Robot Count 및 HP 입력 | 경고 없음 | |
| Custom Inspector | Robot Count 또는 HP를 0으로 설정 | 경고 표시 | |
| EditorWindow | StageConfig 수정 후 목록 갱신 | 변경된 설정 표시 | |
| AssetPostprocessor | Bundle 이름이 지정된 로봇 Prefab Reimport | 누락 경고 없음 | |
| AssetPostprocessor | Bundle 이름이 누락된 로봇 Prefab Reimport | 누락 경고 출력 | |
| AssetPostprocessor | 로봇과 무관한 에셋 Reimport | 로봇 검사 관련 경고 없음 | |

실험을 위해 변경한 잘못된 설정값과 AssetBundle 이름은 검사 후 원래 상태로 복구한다. 복구 후 기존 Robot Assault가 정상적으로 실행되는지 확인한다.

## Implementation Guidelines

- EditorWindow, Custom Inspector 및 AssetPostprocessor 관련 스크립트는 `Assets/Editor/` 또는 Editor 전용 Assembly에 배치한다.
- Runtime에서 사용하는 StageConfig와 게임 코드에는 UnityEditor 전용 API가 포함되지 않도록 한다.
- 필요한 경우 기존 6주차 AssetBundle 빌드 스크립트를 그대로 활용한다.
- 이번 주차에는 작은 개발 도구의 동작 및 기능 정확성에 집중한다. 별도의 성능 측정이나 새로운 Standalone Player 빌드는 요구하지 않는다.

### Discussion Questions

보고서에는 다음 질문에 대한 답변을 간단히 포함한다.

1. ScriptableObject로 Stage 설정을 별도 에셋에 저장하는 것의 장점은 무엇인가?
2. EditorWindow와 Custom Inspector는 어떤 상황에서 사용하는 것이 적합한가?
3. `OnPostprocessAllAssets()`는 어떤 상황에서 호출되는가?
4. AssetPostprocessor를 이용하여 에셋 설정을 검사하면 어떤 개발 과정의 오류를 사전에 발견할 수 있는가?
5. 이번 실습에서 Unity Editor 전용 코드와 Runtime 코드를 어떻게 분리하였는가?

## Deliverables

- Stage Management Tool이 포함된 Unity 프로젝트 (`project/`)
  - StageConfig 및 관련 설정 에셋
  - EditorWindow, Custom Inspector, AssetPostprocessor 구현 코드
- [Weekly Report](../../templates/weekly-report.md)를 활용한 `report.md`
  - 구현한 도구의 기능 및 사용 방법
  - Editor 코드와 Runtime 코드의 분리 방식
  - Functional Validation 결과
  - Custom Inspector, EditorWindow 및 AssetPostprocessor 경고의 대표 화면 또는 로그
  - Discussion Questions에 대한 답변

## Submission

최상위 README의 [Submission Guidelines](../../README.md#submission-guidelines)에 따라 `submission/week07` 브랜치에서 실습을 진행하고 Pull Request를 제출한다.
