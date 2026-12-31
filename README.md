# 매장 방문자 수 집계 | 2024 졸업작품

**실시간 웹카메라 영상을 활용한 매장 방문자 수 집계 및 출력 시스템**

영상에서 사람을 탐지하고 화면에 현재 인원수와 체류시간을 표시하는 프로젝트입니다. YOLOv4의 탐지 결과를 바탕으로 연속된 프레임의 경계 상자를 비교하고, 통계 정보를 별도 창에 표시하는 방식으로 구현했습니다.

## 실제 실행 화면

![원본 후보 노트북의 탐지·통계 실제 출력](https://raw.githubusercontent.com/kbh31506-cmd/kbh31506-cmd/16103262b5b745c9f66980645e8f8f17b9268b8b/projects/vision/docs/demo/runtime-20261230/detection.gif)

[실제 MP4 발췌 (약 14초)](https://raw.githubusercontent.com/kbh31506-cmd/kbh31506-cmd/16103262b5b745c9f66980645e8f8f17b9268b8b/projects/vision/docs/demo/runtime-20261230/detection.mp4) · 2026.12.31 같은 무료 사용 영상(사용자 확인)과 원본 코드로 재실행했으며 탐지 라벨과 통계는 실제 출력입니다.

2026.12.30 OpenCV 4.10 CPU에서 보존 영상 전체 1,193프레임(23.86초)을 재실행했습니다. 입력 경로와 GUI 캡처 방식만 조정했고, CPU 처리 시간은 약 398초로 실시간 성능을 의미하지 않습니다. 아래 두 이미지는 같은 날 초기 5프레임 검증 중의 실제 기록입니다.

![12/30 전체 재실행의 5번째 프레임 실제 YOLOv4 탐지 출력](https://raw.githubusercontent.com/kbh31506-cmd/kbh31506-cmd/16103262b5b745c9f66980645e8f8f17b9268b8b/projects/vision/docs/demo/cover.jpg)

![같은 프레임의 실제 통계창](https://raw.githubusercontent.com/kbh31506-cmd/kbh31506-cmd/16103262b5b745c9f66980645e8f8f17b9268b8b/projects/vision/docs/demo/statistics.png)

2026-12-30 보존된 MP4 영상으로 OpenCV 4.10 CPU 환경에서 원본 후보의 연속 5개 프레임을 다시 실행해 실제 탐지 및 통계창 출력을 확인했습니다. 원본 알고리즘은 수정하지 않고 경로와 화면 출력 캡처만 환경에 맞췄습니다. 5번째 프레임의 통계창에 현재 객체 기록 10개가 표시됐으며 고유 방문자 집계 정확도를 의미하지는 않습니다.

## 기술 스택

Python · Jupyter Notebook · OpenCV DNN · YOLOv4 · NumPy · Pillow

## 구현 구조

![영상 처리 순서](https://raw.githubusercontent.com/kbh31506-cmd/kbh31506-cmd/7d11a00fc3e6930d40e0ed524532b1f9eeb68fb4/projects/vision/docs/portfolio/diagrams/pipeline.png)

입력 → YOLOv4 person 클래스 → NMS → IoU 매칭 → 기록 유지 및 시간 계산 → Pillow 한글 통계창. 탐지 모델은 사전학습 모델을 사용했으며 사람이 등장하는 프레임에서 ID 및 최초 시작 시간을 코드로 연결했습니다.

## 주요 기능

- YOLOv4의 사전학습 모델에서 사람 클래스 탐지
- NMS로 겹치는 탐지 상자 제거
- 이전 프레임과 현재 프레임의 IoU를 비교해 객체 ID 유지
- 탐지 인원수, 평균 인원수 및 체류시간을 한글 통계창으로 표시

## 소스코드

| 경로 | 설명 |
| --- | --- |
| [notebooks/Untitled43.ipynb](notebooks/Untitled43.ipynb) | 2024년 11월 14일 저장된 최종 구현 후보 |
| [notebooks/](notebooks/) | 통계 기능과 영상 처리 관련 원본 개발 버전 6개 |
| [experiments/cpp/](experiments/cpp/) | 2024년 C++ 전신·얼굴 탐지 초기 실험 2개 |

C++ 실험은 Python 졸업작품의 최종 구현과 별개입니다. 원본 소스 내용은 수정하지 않았으며, 공개용 파일 구성만 분리했습니다.

## 실행 방법

[실행 준비 안내](docs/RUN_GUIDE.md) · [실행 준비 패키지](https://github.com/kbh31506-cmd/Graduation_Project/releases)

원본 노트북은 Windows의 고정 경로를 사용합니다. Python 환경, 공식 사전학습 모델, 사용 권한이 있는 영상 파일을 준비한 뒤 실행할 수 있습니다. 배포용 ZIP은 실행 준비 자료를 제공하며, 다운로드만으로 바로 실행되는 설치형 프로그램은 아닙니다.

## 실제 검증 수치

![전체 저장 영상 실행 검증](https://raw.githubusercontent.com/kbh31506-cmd/kbh31506-cmd/7d11a00fc3e6930d40e0ed524532b1f9eeb68fb4/projects/vision/docs/portfolio/diagrams/verification.png)

전체 프레임 중 677개에서 보관 객체 기록 수와 표시 상자 수가 달랐습니다. 이 결과는 정확한 고유 방문자 집계가 아님을 보여 줍니다.

## 검증 범위 및 한계

논문과 원본 노트북 후보의 구현 내용을 대조했고, 이전 3·5프레임 및 2026.12.30 보존 영상 전체 1,193프레임 재실행 기록이 있습니다. 현재 객체 기록 수에는 잠시 사라진 객체가 포함될 수 있으며 기존 시간 계산은 실제 영상 속 체류시간과 일치하지 않을 수 있습니다. 전시 당일의 정확한 파일 버전, 새 PC의 실행 환경, 실제 웹캠 및 장시간 추적 정확도는 별도로 검증하지 않았습니다. 원본의 통계 집계 방식은 수정하지 않았고, 정확한 고유 방문객 누적 수와 체류시간 성능은 정량 검증하지 않았습니다.

[포트폴리오 PDF](https://cdn.jsdelivr.net/gh/kbh31506-cmd/kbh31506-cmd@16103262b5b745c9f66980645e8f8f17b9268b8b/projects/vision/docs/portfolio/portfolio.pdf)

## 외부 자료

YOLOv4 모델은 [Darknet 공식 배포처](https://github.com/AlexeyAB/darknet/releases)에서 다운로드할 수 있습니다. OpenCV와 Pillow는 Python 패키지로 설치하며, Orbit 글꼴은 [공식 프로젝트](https://github.com/JAMO-TYPEFACE/Orbit)에서 제공됩니다. 논문 원본, 개인 영상, SDK 및 대형 바이너리는 소스 저장소에 포함하지 않았습니다. 별도 실행 준비 패키지를 Releases에 제공합니다.
