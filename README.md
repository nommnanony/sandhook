# SandHook Inject

A powerful Android native hooking framework using **SandHook** for ARM64 architecture function interception and modification.

## Overview

This project demonstrates advanced Android hooking techniques using multiple hooking frameworks:
- **SandHook** - Modern ARM64 function hooking
- **And64InlineHook** - 64-bit ARM inline hooking
- **KittyMemory** - Memory patching and manipulation
- **Substrate** - Cross-platform hooking framework
- **Dobby** - Lightweight hooking engine

The application is built as an Android native module that intercepts and controls function calls at runtime, useful for function interception, anti-cheat testing, reverse engineering, and security research.

## Features

- **ARM64 Hooking**: Modern 64-bit ARM architecture support with inline hooks
- **Multiple Hooking Backends**: Support for SandHook, Substrate, and And64InlineHook
- **Memory Patching**: Direct memory modification with backup/restore capabilities
- **Opcode Filtering**: Block suspicious or unwanted opcodes at runtime
- **JNI Integration**: Seamless Java/Native interface
- **Obfuscation Support**: String obfuscation for sensitive data

## Project Structure

```
app/
├── build.gradle              # Gradle build configuration
├── proguard-rules.pro        # ProGuard obfuscation rules
└── src/
    └── main/
        ├── AndroidManifest.xml
        ├── java/             # Java/Kotlin source code
        ├── jni/              # Native C++ code
        │   ├── main.cpp      # JNI entry point
        │   ├── Android.mk    # NDK build configuration
        │   ├── Application.mk
        │   ├── SandHook/     # SandHook framework
        │   ├── KittyMemory/  # Memory operations library
        │   ├── Substrate/    # Substrate framework
        │   ├── And64InlineHook/  # ARM64 inline hooking
        │   ├── dobby/        # Dobby hooking engine
        │   └── Includes/     # Common headers (Logger, Utils, Macros)
        └── res/              # Android resources
```

## Requirements

- Android NDK (for native compilation)
- Android SDK 14+ (minimum SDK level)
- Target SDK 29
- Build Tools 30.0.3+
- Gradle

## Building

### Prerequisites
1. Install Android NDK
2. Set up Android SDK
3. Clone the repository

### Build Steps

```bash
# Clone the repository
git clone https://github.com/nommnanony/sandhook
cd sandhook

# Build the project (Debug)
./gradlew build

# Build the project (Release)
./gradlew assembleRelease

# Build with specific bytecode
./gradlew build -x lint
```

## Architecture Support

The build is configured for multiple architectures:
- `armeabi-v7a` (32-bit ARM)
- `arm64-v8a` (64-bit ARM) - **Primary**
- `x86` (Intel 32-bit)
- `x86_64` (Intel 64-bit)

## Configuration

Edit `app/build.gradle` to modify:
- Target SDK version
- Minimum SDK version
- Architecture filters
- NDK build settings

## Usage

1. Build and deploy the APK to your Android device
2. The native hooks will be initialized when the app loads
3. Function calls matching the filter criteria will be intercepted
4. Blocked opcodes return 0 instead of executing

Example from `main.cpp`:
```cpp
// Hook intercepts calls and blocks suspicious opcodes
__int64_t __fastcall sub_1E3004(__int64_t a1, char* a2, char a3) {
    if(strstr(a2, "opcode_crash") || 
       strstr(a2, "opcode_scan")) {
        return 0LL;  // Block the call
    }
    return osub_1E3004(a1, a2, a3);  // Call original
}
```

## Key Components

### SandHook.h
Modern ARM64 hooking framework providing:
- Quick inline hooks
- Function signature preservation
- Multi-target support

### KittyMemory
Memory operations library:
- `MemoryPatch.h` - Patch memory regions
- `MemoryBackup.h` - Backup/restore memory state
- Memory scanning utilities

### Logger
Debug logging with obfuscation support for sensitive information.

### Includes
- **Macros.h** - Common macros for hook setup
- **obfuscate.h** - String obfuscation
- **Utils.h** - Utility functions

## Compilation Flags

- **Java 8 Support**: Required for modern Android features
- **ProGuard Obfuscation**: Enabled for release builds
- **Multi-DEX**: Disabled (not required)
- **MinifyEnabled**: Release builds are minified

## Important Notes

⚠️ **Legal Disclaimer**: This project is for educational and authorized security research purposes only. Unauthorized use of hooking techniques on apps you don't own or without permission may violate:
- Terms of Service agreements
- Anti-cheat policies
- Local laws regarding unauthorized software modification

Use responsibly and only on applications where you have explicit authorization.

## Troubleshooting

### Build Issues
- Ensure NDK is properly installed and configured
- Check `local.properties` contains correct SDK/NDK paths
- Verify Gradle version compatibility

### Runtime Issues
- Some devices may have SELinux policies preventing hooks
- Some apps may have anti-hook protection
- Debug APK recommended for development; use release builds for production

## Contributing

Contributions are welcome! Please:
1. Fork the repository
2. Create a feature branch
3. Commit your changes
4. Push and create a Pull Request

## References

- [SandHook GitHub](https://github.com/ganyao114/SandHook)
- [Android NDK Documentation](https://developer.android.com/ndk)
- [Substrate Framework](https://www.cydiasubstrate.com/)

## License

Please refer to the LICENSE files included with each component (especially And64InlineHook, SandHook, and Substrate).

## Support

For issues and questions:
- Check existing GitHub issues
- Review build.log for build errors
- Verify NDK/SDK versions
- Test on multiple devices for compatibility

---

**Author**: [Your Name]  
**Last Updated**: February 2026  
**Repository**: https://github.com/nommnanony/sandhook
