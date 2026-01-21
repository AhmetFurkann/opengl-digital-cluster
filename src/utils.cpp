#include "utils.h"

// TO-DO: Handle window width/height in one place!
const float WINDOW_WIDTH = 1920.0;
const float WINDOW_HEIGTH = 1080.0;

float normalize_value(float value, float r_min, float r_max, float t_min, float t_max)
{
  float normalized_value = (value - r_min) / (r_max - r_min) * (t_max - t_min) + t_min;
  return normalized_value;
}

float degreeToRad(float angle)
{
  return angle * M_PI / 180;
}

Point polartToCartesien(float centerX, float centerY, float radius, float angle)
{
  float maxRadius = std::min(WINDOW_WIDTH, WINDOW_HEIGTH);
  // Max Radius is determined to always draw the exact circle!
  if (radius >= maxRadius){
    std::cout << "Circle Data could not generated since the radius higher than window size! \n";
    // Handle here to throw an error!
  }
  // Do not forget The OpenGL Coordinate System ranges between -1.0 and 1.0!
  // Therefore it is normalized according to the Window Heigh/Width
  float radian = degreeToRad(angle);

  Point point;
  point.x = centerX + radius * cos(radian);
  point.y = centerY + radius * sin(radian);

  return point;
}

// For conversion from polar to cartesin this method should be used!!!
// Update the old version or remove it!
glm::vec2 polarCartesien(const glm::vec2 &point, float angleRadians, float radius)
{
    float x = point.x + radius * std::cos(angleRadians);
    float y = point.y + radius * std::sin(angleRadians);
    return glm::vec2(x, y);
}

// void 1DVectorToArray(std::vector<float> vector, float[] array){
//
// };

// The code block below rely on the executable forlder of the project which is "/bin"
fs::path getExecutablePath() {
#if defined(_WIN32)
    char path[MAX_PATH];
    GetModuleFileNameA(NULL, path, MAX_PATH);
    return fs::path(path);
#elif defined(__linux__)
    return fs::read_symlink("/proc/self/exe");
#else
    return fs::current_path();  // fallback
#endif
}

fs::path getProjectRoot() {
    fs::path execPath = getExecutablePath();
    return execPath.parent_path().parent_path();
}