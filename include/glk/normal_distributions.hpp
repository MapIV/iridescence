#ifndef GLK_NORMAL_DISTRIBUTIONS_HPP
#define GLK_NORMAL_DISTRIBUTIONS_HPP

#include <vector>
#include <Eigen/Core>

#include <glk/drawable.hpp>
#include <glk/api_export.hpp>
#include <glk/type_conversion.hpp>

namespace glk {

class Mesh;

/**
 * @brief A drawable class to render a set of normal distributions as ellipsoids.
 *        This class efficiently perform ellipsoids mesh generation using GLSL
 *        compute shader and is much faster than the old implementation.
 */
// GLK_API: this class has constructors in the header. Without dllimport, MSVC consumers would take
// the vftable from the import library (CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS exports it as code).
class GLK_API NormalDistributions : public glk::Drawable {
public:
  NormalDistributions(const float* means, const float* covs, int num_points, float scale = 1.0f);

  // MSVC 2019 (14.29) cannot deduce T/D from Eigen::Matrix<T, D, 1>* and Eigen::Matrix<T, D, D>*
  // together, so every Eigen::Matrix template parameter is spelled out.
  template <typename T, int D, int O1, int R1, int C1, int O2, int R2, int C2>
  NormalDistributions(const Eigen::Matrix<T, D, 1, O1, R1, C1>* means, const Eigen::Matrix<T, D, D, O2, R2, C2>* covs, int num_points, float scale = 1.0f);

  template <typename T, int D, int O1, int R1, int C1, int O2, int R2, int C2, template <class> class Allocator>
  NormalDistributions(
    const std::vector<Eigen::Matrix<T, D, 1, O1, R1, C1>, Allocator<Eigen::Matrix<T, D, 1, O1, R1, C1>>>& means,
    const std::vector<Eigen::Matrix<T, D, D, O2, R2, C2>, Allocator<Eigen::Matrix<T, D, D, O2, R2, C2>>>& covs,
    float scale = 1.0f)
  : NormalDistributions(means.data(), covs.data(), means.size(), scale) {}

  virtual ~NormalDistributions();

  virtual void draw(glk::GLSLShader& shader) const override;

private:
  static std::shared_ptr<glk::GLSLShader> vertices_shader;
  static std::shared_ptr<glk::GLSLShader> indices_shader;

  int num_indices;

  GLuint vao;
  GLuint vbo;
  GLuint ebo;
};

class GLK_API NormalDistributions_old : public glk::Drawable {
public:
  // MSVC 2019 (14.29) cannot deduce T/D from Eigen::Matrix<T, D, 1>* and Eigen::Matrix<T, D, D>*
  // together, so every Eigen::Matrix template parameter is spelled out.
  template <typename T, int D, int O1, int R1, int C1, int O2, int R2, int C2>
  NormalDistributions_old(const Eigen::Matrix<T, D, 1, O1, R1, C1>* means, const Eigen::Matrix<T, D, D, O2, R2, C2>* covs, int num_points, float scale = 1.0f);

  template <typename T, int D, int O1, int R1, int C1, int O2, int R2, int C2, template <class> class Allocator>
  NormalDistributions_old(
    const std::vector<Eigen::Matrix<T, D, 1, O1, R1, C1>, Allocator<Eigen::Matrix<T, D, 1, O1, R1, C1>>>& means,
    const std::vector<Eigen::Matrix<T, D, D, O2, R2, C2>, Allocator<Eigen::Matrix<T, D, D, O2, R2, C2>>>& covs,
    float scale = 1.0f)
  : NormalDistributions_old(means.data(), covs.data(), means.size(), scale) {}

  virtual ~NormalDistributions_old();

  virtual void draw(glk::GLSLShader& shader) const override;

private:
  std::unique_ptr<glk::Mesh> mesh;
};

}  // namespace glk

#endif