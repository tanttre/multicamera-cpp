#include "CameraManager.hpp"

int main()
{
    try
    {
        CameraManager cameraManager;

        uint16_t height = 1080;
        uint16_t width = 1920; 
        double fps = 30.0;

        cameraManager.addCamera(InputSource(std::size_t{1}), height, width, fps);
        cameraManager.addCamera(InputSource(std::size_t{2}), height, width, fps);
        cameraManager.addCamera(InputSource(std::size_t{3}), height, width, fps);

        cameraManager.startAllCameras();
    }
    catch (const std::exception& exception)
    {
        std::cerr << exception.what() << '\n';
    }
    return EXIT_SUCCESS;
}