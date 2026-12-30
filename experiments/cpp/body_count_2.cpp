#include <opencv2/opencv.hpp>
#include <opencv2/objdetect.hpp>

int main()
{
    // 분류기 파일 경로
    cv::String faceCascadePath = "haarcascade_frontalface_default.xml";
    cv::String fullBodyCascadePath = "haarcascade_fullbody.xml";

    // 웹캠 연결
    cv::VideoCapture cap(0);  // 0번 웹캠에 연결
    if (!cap.isOpened()) {
        std::cout << "웹캠을 열 수 없습니다." << std::endl;
        return -1;
    }

    // 얼굴 분류기 객체 생성
    cv::CascadeClassifier faceClassifier;
    if (!faceClassifier.load(faceCascadePath)) {
        std::cout << "얼굴 분류기 파일을 찾을 수 없습니다." << std::endl;
        return -1;
    }

    // 몸 전체 분류기 객체 생성
    cv::CascadeClassifier bodyClassifier;
    if (!bodyClassifier.load(fullBodyCascadePath)) {
        std::cout << "몸 분류기 파일을 찾을 수 없습니다." << std::endl;
        return -1;
    }

    // HOGDescriptor를 사용한 사람 인식 객체 생성
    cv::HOGDescriptor hog;
    hog.setSVMDetector(cv::HOGDescriptor::getDefaultPeopleDetector());

    while (true) {
        cv::Mat frame;
        cap.read(frame); // 웹캠에서 프레임을 읽음

        // 얼굴 인식
        std::vector<cv::Rect> faceRects;
        faceClassifier.detectMultiScale(frame, faceRects, 1.1, 2, 0 | cv::CASCADE_SCALE_IMAGE, cv::Size(30, 30));

        // 몸 인식 (HOG를 사용)
        std::vector<cv::Rect> bodyRects;
        hog.detectMultiScale(frame, bodyRects);

        // 몸 및 얼굴 그리기
        for (size_t i = 0; i < faceRects.size(); i++) {
            cv::rectangle(frame, faceRects[i], cv::Scalar(0, 255, 0), 2);  // 얼굴 사각형 그리기
        }

        for (size_t i = 0; i < bodyRects.size(); i++) {
            cv::rectangle(frame, bodyRects[i], cv::Scalar(255, 0, 0), 2);  // 몸 사각형 그리기
        }

        // 사람 수 계산 (중복이 있을 수 있지만 대략적으로 추정 가능)
        int totalPeople = faceRects.size() + bodyRects.size();

        // 화면에 사람 수 출력
        std::string peopleCountText = "People Count: " + std::to_string(totalPeople);
        cv::putText(frame, peopleCountText, cv::Point(20, 50), cv::FONT_HERSHEY_SIMPLEX, 1, cv::Scalar(0, 255, 255), 2);

        // 영상 출력
        cv::imshow("Full Body and Face Detection", frame);

        if (cv::waitKey(1) == 27) // ESC를 누르면 종료
            break;
    }

    return 0;
}
