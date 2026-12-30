# Windows 실행 준비 안내

이 안내는 2024년 원본 노트북의 경로와 코드 내용을 바꾸지 않고 실행할 환경을 구성하는 방법입니다. 현재 배포 패키지는 다른 PC에서 실제 실행을 검증하지 않았습니다.

## 1. Python 환경 준비

Python 3.8 환경은 당시 개발 기록에 남아 있습니다. 실제 이용 시 지원되는 Python 버전과 호환 가능한 패키지를 설치하고, Jupyter Notebook을 실행하세요.

```powershell
python -m venv .venv
.venv\Scripts\Activate.ps1
python -m pip install opencv-python==4.10.0.84 numpy pillow notebook
python -m notebook
```

## 2. 모델과 영상 준비

원본 코드가 기대하는 경로는 다음과 같습니다.

| 파일 | 경로 |
| --- | --- |
| YOLOv4 구성 | `C:\yolo\yolov4.cfg` |
| 사전학습 가중치 | `C:\yolo\yolov4.weights` |
| COCO 클래스 이름 | `C:\yolo\coco.names` |
| 영상 | `C:\yolo\dong.mp4` |
| Orbit 한글 글꼴 | `C:\Orbit\Orbit-Regular.ttf` |

- ZIP에서 제공한 모델 설정, 가중치 및 클래스 이름을 해당 폴더에 복사합니다.
- ZIP에 포함된 `yolov4.weights`가 있으면 복사하고, 없다면 [공식 yolov4.weights](https://github.com/AlexeyAB/darknet/releases/download/darknet_yolo_v3_optimal/yolov4.weights)를 내려받습니다. 약 246 MiB입니다.
- 사용·공개 권한이 있는 본인의 영상(MP4)을 `dong.mp4` 이름으로 준비합니다. 개인 영상은 패키지에 포함하지 않습니다.
- ZIP의 `font/Orbit-Regular.ttf`를 복사합니다. 글꼴은 [Orbit 공식 프로젝트](https://github.com/JAMO-TYPEFACE/Orbit)의 SIL OFL 1.1 라이선스 글꼴입니다.
- 기존에 같은 이름의 파일이 있다면 덮어쓰지 말고 별도 백업 후 경로를 맞추세요.

## 3. 실행

Jupyter Notebook에서 `notebooks/Untitled43.ipynb`를 열고 첫 번째 코드 셀을 실행합니다. 영상 탐지 창과 Statistics 창이 열립니다. 종료 키는 q입니다.

이 노트북의 입력은 저장된 영상 파일을 가리킵니다. 실제 웹캠을 사용하려면 경로를 수정한 별도 사본이 필요하며 이번 공개본은 원본 상태를 유지했습니다.

## 4. 참고

Python 패키지와 사용 권한이 있는 영상은 별도로 준비해야 합니다. 모델은 Darknet 공식 사전학습 가중치이며, 공식 다운로드 링크도 제공합니다. 2026.12.30 Python 3.12 및 OpenCV 4.10.0.84 headless 환경에서 공식 모델과 보존 영상 1,193프레임의 추론·통계 출력을 확인했습니다. 위 Windows GUI용 OpenCV 버전은 같은 Darknet DNN 호환 버전으로 제시하지만 새 Windows PC의 실행과 실제 웹캠을 확인한 것은 아닙니다.

## 5. 실행 화면과 확인 기준

다음 그림은 원본 후보 코드의 영상 처리 순서를 정리한 설명도입니다. 실제 UI 캡처와 구분합니다.

![영상 처리 순서](https://raw.githubusercontent.com/kbh31506-cmd/kbh31506-cmd/7d11a00fc3e6930d40e0ed524532b1f9eeb68fb4/projects/vision/docs/portfolio/diagrams/pipeline.png)

| 확인할 항목 | 실행 시 확인할 내용 |
| --- | --- |
| 입력 | 영상 파일을 정상적으로 읽고 프레임이 진행되는지 확인 |
| 탐지 | 사람 클래스의 경계 상자·시간 레이블이 출력되는지 확인 |
| 통계 | 별도 통계 창에 인원 기록 및 시간 표시가 나타나는지 확인 |
| 종료 | q로 창을 종료하고 카메라·영상 리소스를 정리하는지 확인 |

![보존 영상의 실제 검출 및 통계 출력 · 인물 식별정보 모자이크](https://raw.githubusercontent.com/kbh31506-cmd/kbh31506-cmd/7d11a00fc3e6930d40e0ed524532b1f9eeb68fb4/projects/vision/docs/demo/runtime-20261230/frame-0500.jpg)

이 화면은 2026.12.30 클라우드에서 보존 영상을 실제로 처리한 결과이며, Windows GUI의 새 실행 결과는 아닙니다. 입력 23.86초의 1,193프레임을 CPU에서 모두 처리했습니다. 실시간 성능, 고유 방문자 수 및 체류시간 정확도를 판정하는 기준으로는 사용할 수 없습니다.

[실제 GIF 및 MP4와 검증 범위](https://github.com/kbh31506-cmd/kbh31506-cmd/blob/portfolio-data/projects/vision/docs/demo/README.md) · [기술 사례집 PDF](https://cdn.jsdelivr.net/gh/kbh31506-cmd/kbh31506-cmd@7d11a00fc3e6930d40e0ed524532b1f9eeb68fb4/projects/vision/docs/portfolio/portfolio.pdf)
