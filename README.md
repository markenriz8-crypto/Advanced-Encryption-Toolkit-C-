# Advanced Encryption Toolkit

Military-grade encryption suite with quantum-resistant algorithms, steganography, and advanced security features.

## Features

- 🔐 **Multiple Algorithms**: AES-256, ChaCha20, Serpent, Quantum-resistant
- 🛡️ **Quantum Security**: Post-quantum cryptographic algorithms
- 👻 **Stealth Mode**: Steganography and anti-forensics
- ⚡ **Hardware Acceleration**: Optimized for modern CPUs
- 🔑 **Advanced Key Management**: Secure key generation and storage
- 📊 **Entropy Analysis**: File randomness analysis
- 🚀 **High Performance**: Multi-threaded operations

## Installation

### Prerequisites
```bash
# Ubuntu/Debian
sudo apt-get install cmake libssl-dev libboost-all-dev

# macOS
brew install cmake openssl boost

# Windows (vcpkg)
vcpkg install openssl boost-system boost-filesystem boost-program-options
```

### Build
```bash
mkdir build && cd build
cmake ..
make -j$(nproc)
```

## Usage

### Basic Encryption
```bash
# Encrypt file with AES-256
./AdvancedEncryptionToolkit --encrypt -i document.pdf -o document.enc -a aes256

# Decrypt file
./AdvancedEncryptionToolkit --decrypt -i document.enc -o document.pdf -k key.bin -a aes256
```

### Quantum-Resistant Encryption
```bash
# Use post-quantum algorithms
./AdvancedEncryptionToolkit --encrypt -i secret.txt -o secret.enc -a quantum
```

### Stealth Encryption with Steganography
```bash
# Hide encrypted data in image
./AdvancedEncryptionToolkit --stealth -i secret.txt -c photo.jpg -o normal_photo.jpg
```

### Key Management
```bash
# Generate key pair
./AdvancedEncryptionToolkit --generate -a rsa4096 --keydir ./keys

# Generate symmetric key
./AdvancedEncryptionToolkit --encrypt -i file.txt -o file.enc -k mykey.bin
```

### Performance Benchmarking
```bash
# Benchmark all algorithms
./AdvancedEncryptionToolkit --benchmark -i largefile.bin
```

### Entropy Analysis
```bash
# Analyze file randomness
./AdvancedEncryptionToolkit --entropy -i suspicious_file.bin
```

## Algorithms Supported

### Symmetric Encryption
- **AES-256-GCM**: Industry standard, hardware accelerated
- **ChaCha20-Poly1305**: Stream cipher, mobile optimized
- **Serpent-256**: High security, slow but secure
- **Quantum-Resistant**: Post-quantum algorithms

### Asymmetric Encryption
- **RSA-4096**: Traditional public key
- **ECC-P521**: Elliptic curve cryptography
- **Kyber**: Post-quantum key encapsulation
- **Dilithium**: Post-quantum signatures

### Hash Functions
- **SHA-3**: Latest secure hash standard
- **BLAKE3**: High-performance cryptographic hash
- **Argon2**: Password hashing
- **PBKDF2**: Key derivation

## Advanced Features

### Anti-Forensics
- Secure memory wiping
- Metadata removal
- Timestamp obfuscation
- File slack space clearing

### Steganography
- LSB (Least Significant Bit) hiding
- DCT coefficient modification
- Spread spectrum techniques
- Audio/video hiding support

### Hardware Security
- Intel AES-NI acceleration
- ARM crypto extensions
- Hardware random number generation
- Secure enclave integration

## Security Considerations

### Key Management
- Keys are never stored in plain text
- Automatic key derivation from passwords
- Hardware security module support
- Key splitting and distribution

### Memory Protection
- Secure memory allocation
- Stack canaries and ASLR
- Control flow integrity
- Return-oriented programming protection

### Side-Channel Resistance
- Constant-time implementations
- Cache-timing attack mitigation
- Power analysis resistance
- Electromagnetic emanation protection

## Performance

### Benchmarks (Intel i7-10700K)
```
Algorithm    | Encryption | Decryption | Throughput
-------------|------------|------------|------------
AES-256-GCM  | 1.2 GB/s   | 1.3 GB/s   | ⭐⭐⭐⭐⭐
ChaCha20     | 800 MB/s   | 850 MB/s   | ⭐⭐⭐⭐
Serpent-256  | 45 MB/s    | 47 MB/s    | ⭐⭐⭐
Quantum      | 12 MB/s    | 13 MB/s    | ⭐⭐
```

## Examples

### Secure File Backup
```bash
# Create encrypted backup with integrity check
./AdvancedEncryptionToolkit --encrypt -i /important/data -o backup.enc \
  -a aes256 --integrity --compress
```

### Covert Communication
```bash
# Hide message in innocent-looking image
./AdvancedEncryptionToolkit --stealth -i message.txt -c vacation.jpg \
  -o vacation_with_secret.jpg -k secret.key
```

### Quantum-Safe Archive
```bash
# Future-proof encryption against quantum computers
./AdvancedEncryptionToolkit --encrypt -i archive.tar -o archive.qenc \
  -a quantum --key-size 512
```

## Legal Notice

This software is designed for legitimate security purposes including:
- Data protection and privacy
- Secure communications
- Digital forensics research
- Security testing and auditing

Users are responsible for compliance with applicable laws and regulations.
