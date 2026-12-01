#include "CameraManager.hpp"

int main()
{
    try
    {
        CameraManager cameraManager;

        auto path = std::filesystem::path("../video/testVideo.mp4");
        uint16_t height = 1080;
        uint16_t width = 1920;
        double fps = 60.0;

        cameraManager.addCamera
        (
            InputSource(path),
            height,
            width,
            fps
        );

        cameraManager.startAllCameras();
    }
    catch (const std::exception& exception)
    {
        std::cerr << exception.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}