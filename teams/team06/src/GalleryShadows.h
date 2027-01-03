#pragma once

#include "GalleryGeometry.h"

namespace team06 {

inline constexpr Vec kPrintRoofMin{-34.31f, 4.47f, -2.66f};
inline constexpr Vec kPrintRoofMax{-16.69f, 4.77f, 12.42f};

void galleryShadows(const citylab::PlotInfo& plot, const citylab::Frame& frame,
                    const glm::mat4& counterformPose, float night, bool marker);

}  // namespace team06
