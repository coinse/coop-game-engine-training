# Week 08 — Mobile Graphics Optimization

- **Period:** 2027.02.15 – 2027.02.21
- **Topic:** Draw Calls, Batching, Shader, Texture Compression, Graphics Frame Analysis
- **Environment:** C#, Unity 6, Robot Assault (Week 04–07), Unity Profiler, Frame Debugger, RenderDoc (Windows 실습 환경 권장)

## Learning Objectives

- Draw Call의 의미와 렌더링 과정에서 발생하는 CPU 및 GPU 비용을 이해한다.
- Batching을 적용하고 렌더링 성능 지표 및 프레임 구성의 변화를 확인한다.
- Unity Frame Debugger와 RenderDoc을 사용하여 한 프레임의 렌더링 과정을 분석한다.
- Lit과 Unlit Shader의 차이 및 Texture Compression의 목적을 이해한다.
- 동일한 조건에서 최적화 전후를 비교하고, 모바일 환경에서 고려할 성능과 품질의 Trade-off를 설명한다.

## Study Materials

### Required Reading

| Material | Section | Key Concepts |
| --- | --- | --- |
| [Introduction to Batching Meshes](https://docs.unity3d.com/6000.0/Documentation/Manual/DrawCallBatching.html) | 본문, Batching 방식 | Draw Call, Static/Dynamic Batching |
| [Rendering Profiler Module](https://docs.unity3d.com/6000.0/Documentation/Manual/ProfilerRendering.html) | 렌더링 성능 지표 | Draw Calls, Batches, SetPass Calls |
| [Introduction to the Frame Debugger](https://docs.unity3d.com/6000.0/Documentation/Manual/FrameDebugger.html) | 기본 개념 및 사용 방법 | Rendering Event, Frame Analysis |
| [RenderDoc Integration](https://docs.unity3d.com/6000.0/Documentation/Manual/RenderDocIntegration.html) | Loading RenderDoc, Frame Capture | Graphics Debugger, GPU Frame Capture |
| [Introduction to Shaders](https://docs.unity3d.com/6000.0/Documentation/Manual/shader-introduction.html) | 기본 개념 | Shader, Material, GPU |
| [GPU Texture Formats Reference](https://docs.unity3d.com/6000.0/Documentation/Manual/texture-formats-reference.html) | Desktop 및 Android/iOS 포맷 | Texture Compression, ETC2, ASTC |

### Additional References

- [Set up GameObjects for Batching](https://docs.unity3d.com/6000.0/Documentation/Manual/DrawCallBatching-SetUp.html)
- [RenderDoc Downloads](https://renderdoc.org/builds)
- [RenderDoc — Supported Platforms and Graphics APIs](https://github.com/baldurk/renderdoc#api-support)

### RenderDoc Environment

이번 교육의 RenderDoc 실습은 **Windows 환경에서 진행하는 것을 기준으로 한다.** Windows에서는 Direct3D 11 등 RenderDoc이 지원하는 Graphics API를 사용한다.

RenderDoc은 **macOS 및 Metal을 공식적으로 지원하지 않는다.** 따라서 macOS에서 실행되는 Unity의 Metal 렌더링은 RenderDoc으로 캡처할 수 없다. RenderDoc 자체는 Windows뿐 아니라 Linux 및 Android 등의 지원 플랫폼에서도 사용 가능하다.

macOS만 사용할 수 있는 경우 Unity Frame Debugger 실습은 그대로 진행하고, RenderDoc 실습을 위한 지원 환경 확보 또는 대체 실습 여부를 조교와 사전에 협의한다.

이번 주차는 모바일 그래픽스의 기본 원리와 렌더링 분석에 집중한다. 실제 모바일 기기에서 실행하거나 Android/iOS 빌드를 생성할 필요는 없다. 별도의 그래픽스 엔진 구현이나 커스텀 셰이더 작성도 요구하지 않는다.

## Assignment: Graphics Optimization of Robot Assault

기존 Robot Assault 프로젝트를 활용하여 렌더링 부하를 분석하고 간단한 최적화를 적용한다. 기존 게임의 기능은 유지하며, 실험을 위해 별도의 Scene을 추가해도 된다.

### Task 1. Draw Call Optimization and Frame Analysis

#### Part A. Batching Experiment

동일한 Mesh를 사용하는 로봇 또는 Cube 100개를 배치한 렌더링 실험용 Scene을 구성한다. 모든 객체가 카메라에 보이도록 배치하고, 공격, 로봇 이동, Stage 전환 등의 게임 로직은 실행하지 않는다.

다음 두 가지 렌더링 조건을 비교한다.

| Method | Description |
| --- | --- |
| Baseline | 각 객체에 별도의 Material 인스턴스를 할당하고 Batching 또는 Instancing을 적용하지 않은 상태 |
| Optimized | 동일한 Mesh 및 Material을 공유하도록 구성하고 프로젝트에서 지원하는 Batching 또는 GPU Instancing을 적용한 상태 |

1. 두 조건에서 객체의 외형, 개수, 위치, 카메라, 조명 및 렌더링 해상도를 동일하게 유지한다. Baseline의 Material 인스턴스도 동일한 Shader와 속성값을 사용한다.
2. 한 가지 최적화 방식(예: Static Batching 또는 GPU Instancing)을 선택하여 적용한다. 모든 Batching 기법을 구현할 필요는 없다.
3. `Window > Analysis > Profiler`에서 Rendering 모듈을 열고 각 조건의 Draw Calls, Batches 및 SetPass Calls를 확인한다.
4. `Window > Analysis > Frame Debugger`에서 렌더링 이벤트를 확인하여 로봇을 그리는 Draw Call이 어떻게 구성되는지 비교한다.
5. 최적화 전후의 화면 출력이 동일한지 확인하고, 선택한 기법과 실험 결과를 정리한다.

| Method | Object Count | Draw Calls | Batches | SetPass Calls |
| --- | ---: | ---: | ---: | ---: |
| Baseline | 100 | | | |
| Optimized | 100 | | | |

#### Experiment Guidelines

- 두 조건에서 동일한 Unity 버전, Render Pipeline, Graphics API 및 실행 환경을 사용한다.
- 그림자, 추가 Camera 및 Post-processing은 가능하면 비활성화하여 비교 조건을 단순화한다.
- 워밍업 후 안정된 프레임에서 지표를 확인한다. Frame Debugger 및 RenderDoc 캡처가 활성화된 상태에서는 성능 측정을 수행하지 않는다.
- Render Pipeline과 Shader에 따라 적용할 수 있는 최적화 기법 및 우선순위가 다르므로 실제 적용 여부를 Frame Debugger에서 확인한다. GPU Instancing 실험에서는 SRP Batcher 등 다른 기법의 영향을 확인한다.
- Static Batching은 움직이지 않는 객체를 대상으로 실험한다.
- SRP Batcher는 CPU의 렌더링 상태 설정 비용을 줄이는 기법으로, 반드시 Draw Call 개수를 줄이는 것은 아니다.
- 결과가 예상과 다르다면 사용한 Render Pipeline, Material 및 Batching 조건을 확인하고 차이가 발생한 이유 또는 실험의 한계를 기록한다.

#### Part B. RenderDoc Frame Capture

Part A의 실험 Scene 또는 기존 Robot Assault의 게임 화면을 RenderDoc으로 캡처한다.

1. Windows 환경에서 RenderDoc을 설치한다.
2. Unity가 지원되는 Graphics API(예: Direct3D 11)를 사용하는지 확인한다. 필요한 경우 설정을 변경하고 안내에 따라 Editor를 재시작한다.
3. Unity 공식 RenderDoc Integration 문서에 따라 Game View에서 RenderDoc을 로드하고 한 프레임을 캡처한다. Unity의 통합 기능을 사용하기 어렵다면 지원되는 API로 빌드한 Robot Assault Standalone Player를 RenderDoc으로 실행하고 캡처해도 된다.
4. RenderDoc의 Event Browser에서 로봇 또는 실험용 Cube를 렌더링하는 Draw Call 하나를 선택한다.
5. 해당 Draw Call에서 사용한 Mesh(또는 Mesh Viewer의 정점 정보), Shader, Texture(사용하는 경우) 및 렌더링 결과(Render Target)를 확인한다.
6. 선택한 Draw Call과 확인한 정보가 포함된 대표 화면을 보고서에 첨부한다.

실험을 위해 필요한 경우 간단한 Texture를 적용한 Material을 사용한다. RenderDoc에서는 프레임 캡처 및 주요 렌더링 리소스의 확인까지만 수행한다. GPU Shader 명령어 분석이나 정밀한 GPU 실행 시간 측정은 요구하지 않는다.

### Task 2. Shader and Texture Optimization

#### Part A. Lit vs Unlit Shader

Task 1의 Scene에서 일부 로봇 또는 Cube에 사용되는 Material을 Lit과 Unlit 계열 Shader로 각각 구성한다. 프로젝트에서 사용 중인 Render Pipeline의 기본 Shader를 활용한다.

1. 동일한 Mesh와 색상 또는 Texture를 사용한 Lit Material과 Unlit Material을 준비한다.
2. Light의 방향이나 강도를 변경하여 두 Material의 화면 출력 차이를 관찰한다.
3. Lit과 Unlit Shader가 조명을 처리하는 방식과 두 Shader의 사용 목적을 설명한다.

| Shader | Appearance under Light Changes | Suitable Use Case |
| --- | --- | --- |
| Lit | | |
| Unlit | | |

Shader 실행 시간 측정이나 HLSL 코드 구현은 요구하지 않는다. 관찰한 화면의 차이와 예상되는 연산 비용의 차이를 설명하되, 측정 없이 실제 성능 향상을 단정하지 않는다.

#### Part B. Texture Compression

로봇 또는 게임 배경에 사용할 Texture 하나를 준비한다. 기존 Texture가 없다면 세부 색상과 패턴이 포함된 1024 × 1024 RGB 또는 RGBA 이미지 한 장을 사용한다.

1. 동일한 원본 이미지를 복제하여 하나는 비압축, 다른 하나는 현재 플랫폼의 지원 압축 포맷으로 Import한다.
2. 두 Texture의 해상도, Mipmap, Read/Write 설정 등 압축 포맷 이외의 조건을 동일하게 유지한다.
3. Texture Inspector 및 Preview에서 실제 Import된 포맷, 표시되는 메모리 크기 정보와 화질의 차이를 비교한다. 필요하면 5주차 Memory Profiler를 활용하여 Texture 메모리를 확인한다.
4. 동일한 Material 및 Mesh에 각 Texture를 적용하여 화면에서 품질 차이를 관찰한다.
5. 공식 자료를 참고하여 모바일에서 주로 사용하는 ETC2 및 ASTC의 특징을 간단히 정리한다.

| Texture | Imported Format | Resolution | Memory Size (KB/MB) | Visual Quality |
| --- | --- | --- | ---: | --- |
| Uncompressed | | | | |
| Compressed | | | | |

현재 실행 플랫폼에서 확인한 결과와 모바일용 압축 포맷에 대한 조사를 구분한다. 원본 PNG/JPG의 디스크 파일 크기와 GPU가 사용하는 Texture의 메모리 크기는 서로 다른 지표이다. 메모리 크기를 직접 확인하기 어려우면 포맷과 해상도에 따른 이론적 크기를 계산하고 추정치임을 명시한다.

## Discussion Questions

보고서에는 다음 질문에 대한 답변을 간단히 포함한다.

1. Draw Call이란 무엇이며, Batching이 렌더링 과정의 어떤 비용을 줄일 수 있는가?
2. Draw Calls, Batches 및 SetPass Calls는 각각 어떤 지표인가? Task 1의 최적화 전후 결과를 연결하여 설명한다.
3. Unity Profiler의 Rendering 모듈, Frame Debugger 및 RenderDoc을 통해 각각 어떤 정보를 확인할 수 있는가?
4. Lit과 Unlit Shader는 조명을 처리하는 방식에서 어떤 차이가 있으며, 각각 어떤 상황에 사용하는 것이 적합한가?
5. Texture Compression은 GPU 메모리 사용량과 화질에 어떤 영향을 줄 수 있는가? 모바일 환경에서 Texture 포맷을 선택할 때 무엇을 고려해야 하는가?

## Deliverables

- 그래픽스 실험이 포함된 Unity 프로젝트 (`project/`)
  - 실험용 Scene과 실행 및 조건 전환 방법
  - 실험에 사용한 Material 및 Texture
- [Weekly Report](../../templates/weekly-report.md)를 활용한 `report.md`
  - Unity 버전, OS, 하드웨어, Render Pipeline 및 Graphics API
  - Draw Call/Batches/SetPass Calls 비교 결과와 해석
  - Unity Frame Debugger 및 RenderDoc 분석 결과와 대표 화면
  - Lit/Unlit Shader 비교 및 Texture Compression 결과
  - Discussion Questions에 대한 답변

대용량 RenderDoc 캡처 파일 및 빌드 결과물은 저장소에 포함하지 않는다. 필요한 분석 결과는 표와 화면 캡처로 정리한다.

## Submission

최상위 README의 [Submission Guidelines](../../README.md#submission-guidelines)에 따라 `submission/week08` 브랜치에서 실습을 진행하고 Pull Request를 제출한다.

## Final Presentation

8주차까지 교육 및 실습 과제를 완료한다. 2027.02.22–02.24 중 협의한 일정에 최종 발표 및 질의응답을 진행한다. 별도의 신규 구현 과제는 요구하지 않는다.

**발표 시간:** 15–20분 (질의응답 약 10분)

발표는 다음 내용을 중심으로 구성한다.

- 8주간 학습한 핵심 개념 및 주요 실습 결과
- Robot Assault 프로젝트의 주요 기능과 구현 내용
- 대표 성능 분석 실험의 문제, 가설, 측정 방법 및 최적화 전후 비교
- 교육을 통해 보완한 역량과 실험의 한계 또는 향후 학습 계획

발표 자료는 `final-presentation/`에 정리한다. 모든 주차의 실습 내용을 상세하게 발표하기보다는 대표적인 결과와 직접 얻은 교훈을 중심으로 설명한다.
