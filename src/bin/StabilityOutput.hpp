#ifndef EVADE_STABILITYOUTPUT_H
#define EVADE_STABILITYOUTPUT_H

#include <string>
#include <vector>
#include <fstream>
/** @file */
#include "EVADE/FieldspacePoint.hpp"

/**
 * Prints the results of the Stability calculations to a file.
 * The resulting file is a tab seperated tabular file.
 * If the Model has two fields called `x1` and `x2` the file would look
 * something like:
 * ```
 * index  init_V init_x1 init_x2 fast_B fast_V fast_x1 fast_x2 deep_B deep_V deep_x1 deep_x2
 * point0 -1000. 240.0   11.0    39.0   -3e5   2200.1  -100.   1200.  -6e6   1700.   -2800.
 * point1 ...
 * ```
 * with each whitespace replaced by a single `\t`.
 * The `init_` columns refer to the initial vacuum of the point, the `fast_` to
 * the point with the lowest bounce action and the `deep_` to the one with the
 * lowest value of the potential.
 */
class StabilityOutput {
  std::ofstream file_;

public:

  /**
   * Constructs an output object which writes to the given file.
   * It also writes a header row using the fieldnames.
   * @param filepath   the file to write to
   * @param fieldnames names of the fields
   */
  StabilityOutput(
    const std::string&       filepath,
    std::vector<std::string> fieldnames);

  /**
   * Writes the interesting FieldspacePoints from the results.
   * @param pointID the ID to relate this output to the input
   * @param results the vector of FieldspacePoints with calculated bounces
   */
  void Write(const std::string&           pointID,
             std::vector<FieldspacePoint> results);
};

/** @relates StabilityOutput
 * Find the FieldspacePoint with the deepest potential.
 * This is massively inefficient, but that should not be an importand issue.
 * @param  points the points to look in
 * @return        reference to the deepest among the points
 */
const FieldspacePoint& GetDeepest(const std::vector<FieldspacePoint>& points);

/** @relates StabilityOutput
 * Find the FieldspacePoint with the fastest tunneling.
 * @param  points the points to look in
 * @return        reference to the fastest among the points
 */
const FieldspacePoint& GetFastest(const std::vector<FieldspacePoint>& points);

/** @relates StabilityOutput
 * Find the FieldspacePoint with the deepest potential. The tunneling calculator
 * sets the bounce of the initial vacuum to -2. which is used here. If the
 * initial vacuum is not in the points a static reference to the trivial all
 * zero vacuum is returned.
 * @param  points the points to look in
 * @return        reference to the initial vacuum
 */
const FieldspacePoint& GetInitial(const std::vector<FieldspacePoint>& points);


/**
 * Counts the number of points, the number of deeper points and the number of
 * points degenerate with the initial vacuum.
 * @param  points the points to look in
 * @return        {# of points, # of deeper points, # of degenerate points}
 */
std::vector<size_t> CountStatistics(const std::vector<FieldspacePoint>& points);


#endif
