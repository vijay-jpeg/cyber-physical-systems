/*
 * Copyright (C) 2020  Christian Berger
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

// Include the single-file, header-only middleware libcluon to create high-performance microservices
#include "cluon-complete.hpp"
// Include the OpenDLV Standard Message Set that contains messages that are usually exchanged for automotive or robotic applications 
#include "opendlv-standard-message-set.hpp"
#include <ctime>

#include <string>

// Include the GUI and image processing header files from OpenCV
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>

int32_t main(int32_t argc, char **argv) {
    int32_t retCode{1};
    // Parse the command line parameters as we require the user to specify some mandatory information on startup.
    auto commandlineArguments = cluon::getCommandlineArguments(argc, argv);
    if ( (0 == commandlineArguments.count("cid")) ||
         (0 == commandlineArguments.count("name")) ||
         (0 == commandlineArguments.count("width")) ||
         (0 == commandlineArguments.count("height")) ) {
        std::cerr << argv[0] << " attaches to a shared memory area containing an ARGB image." << std::endl;
        std::cerr << "Usage:   " << argv[0] << " --cid=<OD4 session> --name=<name of shared memory area> [--verbose]" << std::endl;
        std::cerr << "         --cid:    CID of the OD4Session to send and receive messages" << std::endl;
        std::cerr << "         --name:   name of the shared memory area to attach" << std::endl;
        std::cerr << "         --width:  width of the frame" << std::endl;
        std::cerr << "         --height: height of the frame" << std::endl;
        std::cerr << "Example: " << argv[0] << " --cid=253 --name=img --width=640 --height=480 --verbose" << std::endl;
    }
    else {
        // Extract the values from the command line parameters
        const std::string NAME{commandlineArguments["name"]};
        const uint32_t WIDTH{static_cast<uint32_t>(std::stoi(commandlineArguments["width"]))};
        const uint32_t HEIGHT{static_cast<uint32_t>(std::stoi(commandlineArguments["height"]))};
        const bool VERBOSE{commandlineArguments.count("verbose") != 0};

        // Attach to the shared memory.
        std::unique_ptr<cluon::SharedMemory> sharedMemory{new cluon::SharedMemory{NAME}};
        if (sharedMemory && sharedMemory->valid()) {
            std::clog << argv[0] << ": Attached to shared memory '" << sharedMemory->name() << " (" << sharedMemory->size() << " bytes)." << std::endl;

            // Interface to a running OpenDaVINCI session where network messages are exchanged.
            // The instance od4 allows you to send and receive messages.
            cluon::OD4Session od4{static_cast<uint16_t>(std::stoi(commandlineArguments["cid"]))};

            opendlv::proxy::GroundSteeringRequest gsr;
            std::mutex gsrMutex;
            auto onGroundSteeringRequest = [&gsr, &gsrMutex](cluon::data::Envelope &&env){
                // The envelope data structure provide further details, such as sampleTimePoint as shown in this test case:
                // https://github.com/chrberger/libcluon/blob/master/libcluon/testsuites/TestEnvelopeConverter.cpp#L31-L40
                std::lock_guard<std::mutex> lck(gsrMutex);
                gsr = cluon::extractMessage<opendlv::proxy::GroundSteeringRequest>(std::move(env));
                // std::cout << "lambda: groundSteering = " << gsr.groundSteering() << std::endl;
            };

            od4.dataTrigger(opendlv::proxy::GroundSteeringRequest::ID(), onGroundSteeringRequest);

            // Endless loop; end the program by pressing Ctrl-C.
            int outside = 0;
            int inside = 0;
            while (od4.isRunning()) {
                // OpenCV data structure to hold an image.
                cv::Mat img;

                // Wait for a notification of a new frame.
                sharedMemory->wait();

                // Lock the shared memory.
                sharedMemory->lock();
                {
                    // Copy the pixels from the shared memory into our own data structure.
                    cv::Mat wrapped(HEIGHT, WIDTH, CV_8UC4, sharedMemory->data());
                    img = wrapped.clone();
                }
                // TODO: Here, you can add some code to check the sampleTimePoint when the current frame was captured.
                cluon::data::TimeStamp frameTimeStamp = std::get<1>(sharedMemory->getTimeStamp());
                
                sharedMemory->unlock();

                // TODO: Do something with the frame.
                // Example: Draw a red rectangle and display image.

                cv::Mat hsv;
                // Convert from RGB (or BGR since opencv flips the bits)
                cv::cvtColor(img, hsv, cv::COLOR_BGR2HSV);
                // Set scales for blue cones to be detected
                cv::Scalar hsvBlueLow(110, 50, 50);
                cv::Scalar hsvBlueHigh(130, 255, 255);
                // Create a mat where we can put the filtered image
                cv::Mat detectedBlueCones;
                // Set the detected mat as anything in the hsv mat that is within the range low and high
                cv::inRange(hsv, hsvBlueLow, hsvBlueHigh, detectedBlueCones);
                

                // Repeat for yellow cones to get both sides
                cv::Scalar hsvYellowLow(20, 100, 100);
                cv::Scalar hsvYellowHigh(35, 255, 255);
                cv::Mat detectedYellowCones;
                cv::inRange(hsv, hsvYellowLow, hsvYellowHigh, detectedYellowCones);
                
                // Make a mat for all detected cones 
                cv::Mat detectedCones;
                // Puts the detected cones from both the blue and yellow mat into the combined mat
                cv::bitwise_or(detectedBlueCones, detectedYellowCones, detectedCones);
                
                // Make a list to put the contours in
                std::vector<std::vector<cv::Point>> contours;
                // Find contours in the filtered black/white image, then apply some algorithms, you can view the algorithms here for more information
                // https://docs.opencv.org/3.4/d3/dc0/group__imgproc__shape.html#ga4303f45752694956374734a03c54d5ff
                // https://docs.opencv.org/3.4/d3/dc0/group__imgproc__shape.html#ga819779b9857cc2f8601e6526a3a5bc71
                cv::findContours(detectedBlueCones, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
		float bluex = 0;
		float bluey = 0;
                for (const auto& contour : contours) {
                    if (cv::contourArea(contour) > 40) { // filter out small groups
                        if (cv::contourArea(contour) < 800) { // Filter out very large group 
				 cv::Rect box = cv::boundingRect(contour); // Create a box around the contour
                            cv::rectangle(detectedCones, box, cv::Scalar(240, 100, 100), 2); // draw the box to the detected cones img
				if (box.y > bluey) {
					bluex = box.x;
					bluey = box.y;
				}
				
                        }
                    }
                }

		std::vector<std::vector<cv::Point>> yellowContours;
		cv::findContours(detectedYellowCones, yellowContours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
                float yellowx = 0;
                float yellowy = 0;
                for (const auto& contour : yellowContours) {
                    if (cv::contourArea(contour) > 40) { // filter out small groups
                        if (cv::contourArea(contour) < 800) { // Filter out very large group
                                 cv::Rect box = cv::boundingRect(contour); // Create a box around the contour
                            cv::rectangle(detectedCones, box, cv::Scalar(240, 100, 100), 2); // draw the box to the det>
				if (box.y > yellowy){
					yellowx = box.x;
					yellowy = box.y;
				}
                        }
                    }
		}
		// steering wheel calculations
		int maxWidth = img.cols;
		if (yellowx == 0) yellowx = maxWidth;
		float midpoint = (bluex + yellowx) / 2.0;
		float centreFrame = maxWidth / 2.0;
        
        int maxHeight = img.rows;

        float heightDiff = bluey - yellowy;

        int lowerSide = heightDiff > 0 ? 1 : -1; 

        int heightDiffPercentage = (heightDiff / maxHeight) * 100;

        int midpointPixelOffset = heightDiffPercentage / 10;




		int pixelOffset = centreFrame - midpoint + midpointPixelOffset * lowerSide;
		float steeringAngleCap = 0.30; // assumes steering angle is capped at .3

		float finalSteeringAngle = pixelOffset * 0.0015; // 0.0015 arbitrary number that scales down pixels to a steering angle
		if (finalSteeringAngle > steeringAngleCap) finalSteeringAngle = steeringAngleCap;
		if (finalSteeringAngle < -steeringAngleCap) finalSteeringAngle = -steeringAngleCap; 


		std::cout << "blue x: " << bluex << " yellow x: " << yellowx <<" steering angle: > " << finalSteeringAngle << std::endl;

                cv::imshow("Detected Cones", detectedCones);

                

                // If you want to access the latest received ground steering, don't forget to lock the mutex:
                {
                    std::lock_guard<std::mutex> lck(gsrMutex);
                    //std::cout << "main: groundSteering = " << gsr.groundSteering() <<"\\\\\\\\ our steering angle"<< finalSteeringAngle << std::endl; // Comment out unnecessary prints
                    float diff = abs(gsr.groundSteering()) - abs(finalSteeringAngle);
                    if(diff < 0.1 && diff > -0.1 && gsr.groundSteering() != 0){
                        inside++;
                    }
                    else if (gsr.groundSteering() != 0){
                        outside++;
                    }
                    char* group = "group-03;";
                    int64_t sampleTimeStampSeconds = frameTimeStamp.seconds();
                    int64_t sampleTimeStampMs = frameTimeStamp.microseconds();
                    
                    std::cout << group << sampleTimeStampSeconds << sampleTimeStampMs << ";" << finalSteeringAngle << std::endl;
                }

                // Display image on your screen.
                if (VERBOSE) {
                    cv::imshow(sharedMemory->name().c_str(), img);
                    cv::waitKey(1);
                }
                float percentage = static_cast<float>(inside) / (inside + outside);
                std::cout << "Percentage: " << percentage << std::endl;
            }
            
        }
        retCode = 0;
    }
    return retCode;
}
