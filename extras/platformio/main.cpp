// With PlatformIO, select a sketch using PLATFORMIO_BUILD_SRC_FLAGS=-DAIRNGIN_EXAMPLE=N.
#ifndef AIRNGIN_EXAMPLE
#define AIRNGIN_EXAMPLE 1
#endif
#if AIRNGIN_EXAMPLE == 1
#include "../../examples/ManagedLED/ManagedLED.ino"
#elif AIRNGIN_EXAMPLE == 2
#include "../../examples/DirectNetwork/DirectNetwork.ino"
#elif AIRNGIN_EXAMPLE == 3
#include "../../examples/EncryptedTelemetry/EncryptedTelemetry.ino"
#elif AIRNGIN_EXAMPLE == 4
#include "../../examples/TimeAndNotification/TimeAndNotification.ino"
#elif AIRNGIN_EXAMPLE == 5
#include "../../examples/AnalyzerText/AnalyzerText.ino"
#else
#error "Choose AIRNGIN_EXAMPLE 1 through 5."
#endif
