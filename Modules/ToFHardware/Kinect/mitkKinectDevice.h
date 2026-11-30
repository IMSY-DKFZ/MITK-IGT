/*============================================================================

The Medical Imaging Interaction Toolkit (MITK)

Copyright (c) German Cancer Research Center (DKFZ)
All rights reserved.

Use of this source code is governed by a 3-clause BSD license that can be
found in the LICENSE file.

============================================================================*/
#ifndef mitkKinectDevice_h
#define mitkKinectDevice_h

#include <MitkKinectExports.h>
#include "mitkCommon.h"
#include "mitkToFCameraDevice.h"
#include "mitkKinectController.h"

#include "itkObject.h"
#include "itkObjectFactory.h"


namespace mitk
{
  /**
  * @brief Interface for all representations of Kinect devices.
  * KinectDevice internally holds an instance of KinectController and starts a thread
  * that continuously grabs images from the controller. A buffer structure buffers the last acquired images
  * to provide the image data loss-less.
  *
  * \throws mitkException In case of no connection, an exception is thrown!
  *
  * @ingroup ToFHardware
  */
  class MITKKINECT_EXPORT KinectDevice : public ToFCameraDevice
  {
  public:

    mitkClassMacro( KinectDevice , ToFCameraDevice );

    itkFactorylessNewMacro(Self);

    itkCloneMacro(Self);

    /*!
    \brief opens a connection to the ToF camera
    \throws mitkException In case of no connection, an exception is thrown!
    */
    bool OnConnectCamera() override;
    /*!
    \brief closes the connection to the camera
    */
    bool DisconnectCamera() override;
    /*!
    \brief starts the continuous updating of the camera.
    A separate thread updates the source data, the main thread processes the source data and creates images and coordinates
    \throws mitkException In case of no connection, an exception is thrown!
    */
    void StartCamera() override;
    /*!
    \brief stops the continuous updating of the camera
    */
    void StopCamera() override;
    /*!
    \brief updates the camera for image acquisition
    \throws mitkException In case of no connection, an exception is thrown!
    */
    void UpdateCamera() override;
    /*!
    \brief returns whether the camera is currently active or not
    */
    bool IsCameraActive() override;
    /*!
    \brief gets the amplitude data from the ToF camera as the strength of the active illumination of every pixel. Caution! The user is responsible for allocating and deleting the images.
    These values can be used to determine the quality of the distance values. The higher the amplitude value, the higher the accuracy of the according distance value
    \param imageSequence the actually captured image sequence number
    \param amplitudeArray contains the returned amplitude data as an array.
    */
    void GetAmplitudes(float* amplitudeArray, int& imageSequence) override;
    /*!
    \brief gets the intensity data from the ToF camera as a greyscale image. Caution! The user is responsible for allocating and deleting the images.
    \param intensityArray contains the returned intensities data as an array.
    \param imageSequence the actually captured image sequence number
    */
    void GetIntensities(float* intensityArray, int& imageSequence) override;
    /*!
    \brief gets the distance data from the ToF camera measuring the distance between the camera and the different object points in millimeters. Caution! The user is responsible for allocating and deleting the images.
    \param distanceArray contains the returned distances data as an array.
    \param imageSequence the actually captured image sequence number
    */
    void GetDistances(float* distanceArray, int& imageSequence) override;
    /*!
    \brief gets the 3 images (distance, amplitude, intensity) from the ToF camera. Caution! The user is responsible for allocating and deleting the images.
    \param distanceArray contains the returned distance data as an array.
    \param amplitudeArray contains the returned amplitude data as an array.
    \param intensityArray
    \param sourceDataArray
    \param requiredImageSequence
    \param capturedImageSequence the actually captured image sequence number.
    \param rgbDataArray
    */
    void GetAllImages(float* distanceArray, float* amplitudeArray, float* intensityArray, char* sourceDataArray,
                      int requiredImageSequence, int& capturedImageSequence, unsigned char* rgbDataArray=nullptr) override;
    /*!
    \brief returns the corresponding camera controller
    */
    KinectController::Pointer GetController();

    /*!
    \brief set a BaseProperty
    */
    void SetProperty( const char *propertyKey, BaseProperty* propertyValue ) override;
    /*!
    \brief returns the width of the RGB image
    */
    int GetRGBCaptureWidth() override;
    /*!
    \brief returns the height of the RGB image
    */
    int GetRGBCaptureHeight() override;

  protected:

    KinectDevice();

    ~KinectDevice();

    /*!
    \brief Thread method continuously acquiring images from the ToF hardware
    */
    void Acquire();
    /*!
    \brief moves the position pointer m_CurrentPos to the next position in the buffer if that's not the next free position to prevent reading from an empty buffer
    */
    void GetNextPos();
    KinectController::Pointer m_Controller; ///< corresponding CameraController

    float** m_DistanceDataBuffer; ///< buffer holding the last distance images
    float** m_AmplitudeDataBuffer; ///< buffer holding the last infra-red (IR) images
    unsigned char** m_RGBDataBuffer; ///< buffer holding the last RGB image

  private:

  };
} //END mitk namespace
#endif
