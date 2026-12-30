#include <opencv2/opencv.hpp>

int main()
{
    // 분류기 파일 경로
    cv::String fullBodyCascadePath = "haarcascade_fullbody.xml";
    cv::String upperBodyCascadePath = "haarcascade_upperbody.xml";
    cv::String lowerBodyCascadePath = "haarcascade_lowerbody.xml";

    // 웹캠 연결
    cv::VideoCapture cap(0);  // 0번 웹캠에 연결
    if (!cap.isOpened()) {
        std::cout << "웹캠을 열 수 없습니다." << std::endl;
        return -1;
    }

    // 분류기 객체 생성
    cv::CascadeClassifier fullBodyClassifier, upperBodyClassifier, lowerBodyClassifier;
    if (!fullBodyClassifier.load(fullBodyCascadePath) ||
        !upperBodyClassifier.load(upperBodyCascadePath) ||
        !lowerBodyClassifier.load(lowerBodyCascadePath)) {
        std::cout << "분류기 파일을 찾을 수 없습니다." << std::endl;
        return -1;
    }

    while (true) {
        cv::Mat frame, grayFrame;
        cap.read(frame);  // 웹캠에서 프레임을 읽음

        // 그레이스케일 변환 및 히스토그램 평활화
        cv::cvtColor(frame, grayFrame, cv::COLOR_BGR2GRAY);
        cv::equalizeHist(grayFrame, grayFrame);

        // 전신 인식
        std::vector<cv::Rect> fullBodyRects;
        fullBodyClassifier.detectMultiScale(grayFrame, fullBodyRects, 1.05, 5, 0 | cv::CASCADE_SCALE_IMAGE, cv::Size(100, 100));

        // 상반신 인식
        std::vector<cv::Rect> upperBodyRects;
        upperBodyClassifier.detectMultiScale(grayFrame, upperBodyRects, 1.05, 5, 0 | cv::CASCADE_SCALE_IMAGE, cv::Size(50, 50));

        // 하반신 인식
        std::vector<cv::Rect> lowerBodyRects;
        lowerBodyClassifier.detectMultiScale(grayFrame, lowerBodyRects, 1.05, 5, 0 | cv::CASCADE_SCALE_IMAGE, cv::Size(50, 50));

        // 중복된 탐지 결과를 제거하는 함수
        auto removeOverlaps = [](std::vector<cv::Rect>& rects) {
            std::vector<cv::Rect> result;
            for (size_t i = 0; i < rects.size(); i++) {
                bool overlap = false;
                for (size_t j = 0; j < result.size(); j++) {
                    if ((rects[i] & result[j]).area() > 0.5 * rects[i].area()) {
                        overlap = true;
                        break;
                    }
                }
                if (!overlap) {
                    result.push_back(rects[i]);
                }
            }
            rects = result;
        };

        // 중복된 탐지 결과를 제거
        removeOverlaps(fullBodyRects);
        removeOverlaps(upperBodyRects);
        removeOverlaps(lowerBodyRects);

        // 모든 탐지 결과를 하나로 통합
        std::vector<cv::Rect> allRects = fullBodyRects;
        allRects.insert(allRects.end(), upperBodyRects.begin(), upperBodyRects.end());
        allRects.insert(allRects.end(), lowerBodyRects.begin(), lowerBodyRects.end());

        // Non-Maximum Suppression 적용
        std::vector<int> indices;
        std::vector<float> confidences(allRects.size(), 1.0f);  // 신뢰도 값을 임시로 1.0으로 설정
        cv::dnn::NMSBoxes(allRects, confidences, 0.5, 0.4, indices);

        // 탐지된 객체 그리기
        for (size_t i = 0; i < indices.size(); i++) {
            cv::Rect rect = allRects[indices[i]];
            cv::rectangle(frame, rect, cv::Scalar(0, 255, 0), 2);
        }

        // 탐지된 객체 수 화면에 표시
        std::string peopleCountText = "People Count: " + std::to_string(indices.size());
        cv::putText(frame, peopleCountText, cv::Point(20, 50), cv::FONT_HERSHEY_SIMPLEX, 1.0, cv::Scalar(0, 255, 255), 2);

        // 영상 출력
        cv::imshow("Upper Body, Lower Body, and Full Body Detection", frame);

        if (cv::waitKey(1) == 27)  // ESC를 누르면 종료
            break;
    }

    return 0;
}
