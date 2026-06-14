## Concept

The objective of this micro-service is to process the visual data from a cyber-physical system, the video feed from an autonomous RC car, to compute accurate steering instructions in real-time. The system employs a publisher-subscriber architecture, using the libcluon middleware and shared memory spaces to obtain ARGB video frames sequentially. The conceptual pipeline goes: c0llect raw data -> transform/filter -> estimate current state -> control next state (steering algorithm).

### Data Transformation

The input frame is converted from BGR to the HSV (Hue, Saturation, Value) colour space. HSV decouples chrominance (colour) from lighting and shading (luminascence) [3], making it significantly easier to manipulate the image to isolate the blue and yellow cones; the particular allowed ranges for the HSV values were chosen through trial and review.
Thus two specific colour masks are defined:

Blue Cones: Hue [110, 130], Saturation [50, 255], Value [50, 255]
Yellow Cones: Hue [20, 35], Saturation [100, 255], Value [100, 255]

Only pixels falling within this range are retained in the resulting image. To narrow down the cones even further, the image undergoes contour screening (using the opencv function cv::findContours). To prevent false positives from background artefacts that survived the filters, each contour area was subject to a spatial bandpass-like filter. Contours were only considered valid cones if it is below the maximum area size of 800 pixels and above the minimum size of 40 pixels. The thresholds were heuristically derived to ensure smaller environmental noise or large aberrations were discarded. To perceive only the two closest blue and yellow cones per frame, the algorithm also filters out the remaining valid contours. 

### Steering Algorithm

The primary objective of this part is to maintain the trajectory of the car so that it is equally far away from each of the closest cones. The target point in the 2D plane (xmid) that the steering must point to is calculated as the average x-coordinates of the closest blue (xblue) and yellow (xyellow) cones:  xmid = (xblue + xyellow) / 2 
If a yellow cone is missing entirely in the frame, then the xyellow defaults to the maxWidth of the image.

Approaching cones at certain angles causes perspective shifts that make the visually closer cone to appear significantly lower in the frame compared to the farther one, to prevent this from skewing the calculated midpoint towards the closer cone, we needed to apply a correction factor based on the height difference of the cones. The algorithm calculates the vertical difference (Δy = yblue -  yyellow) and normalises it against the maximum frame height (ymax). This gives us a proportional offset that can be applied to the midpoint, ensuring it is closer to the one in reality.
Pshift = (Δy / ymax) * c
Where c is a constant for scaling (concluded empirically as dividing the height difference percentage by 10). The final pixel offset is the difference between the frame’s true center (xcenter) and the corrected target midpoint. Lastly a constant scaling factor is used to convert the offset into a steering angle. The scaling factor was also derived empirically, adjusted after testing which values best map pixel distances to physical steering of the car. Finally we chose to limit the magnitude of the steering angle using an arbitrary cap that helped avoid sudden spikes in steering due to infrequently inaccurate calculations.

To validate performance, our algorithm includes an internal assertion loop. After working with the visual component to compute a steering angle; it compares it to a target steering angle, taken directly from the .rec file by subscribing to an opendlv::proxy::GroundSteeringRequest message, which acts as an established baseline. A computed angle is said to comply with the baseline if the difference in magnitude of the angles is < 0.1.

After an iteration of the algorithm has been executed on a .rec file, a graph is plotted of the computed and actual steering angles against the timestamps of each video frame, this allowed us to test our approach in a broader context and helped narrow down the aforementioned scaling constants.


---

## Way of Working

### Adding New Features
1. Create a new branch from `main` with a descriptive name:
   ```bash
   git checkout -b feature/your-feature-name
   ```
2. Make your changes with meaningful commits following our commit message style (see below)
3. Push the branch to GitLab:
   ```bash
   git push origin feature/your-feature-name
   ```
4. Open a Merge Request (MR) on GitLab targeting `main`
5. At least one other team member must review and approve the MR
6. After approval, merge into `main` and delete the feature branch

### Fixing Bugs
1. Create a new branch from `main` with a descriptive name:
   ```bash
   git checkout -b fix/short-description-of-bug
   ```
2. Fix the bug and commit with a clear message describing what was wrong and what was fixed
3. Push the branch and open a Merge Request
4. At least one team member reviews the fix before merging into `main`

---

## Commit Message Style

### Structure
```
<type>: <short summary in imperative mood>

<optional body explaining WHY the change was made, wrapped at 72 chars>
```

### Types
- `feat` — a new feature
- `fix` — a bug fix
- `docs` — documentation changes
- `refactor` — code restructuring without changing behaviour
- `test` — adding or updating tests
- `chore` — maintenance tasks

### Examples
```
feat: add primality check for even numbers

fix: correct off-by-one error in prime loop

docs: update README with build instructions
```

### Rules
- Use the imperative mood: "add" not "added" or "adds"
- Do not end the subject line with a period
- Capitalize the first letter of the subject
- Keep the subject line under 50 characters
- Separate subject from body with a blank line if body is needed
