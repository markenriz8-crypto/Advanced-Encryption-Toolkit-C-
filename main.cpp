#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <chrono>
#include <boost/program_options.hpp>
#include <boost/filesystem.hpp>
#include "encryption_engine.hpp"
#include "key_manager.hpp"
#include "quantum_resistant.hpp"
#include "stealth_crypto.hpp"

namespace po = boost::program_options;
namespace fs = boost::filesystem;

class AdvancedEncryptionToolkit {
private:
    std::unique_ptr<EncryptionEngine> engine;
    std::unique_ptr<KeyManager> keyManager;
    std::unique_ptr<QuantumResistant> quantumCrypto;
    std::unique_ptr<StealthCrypto> stealthCrypto;

public:
    AdvancedEncryptionToolkit() {
        engine = std::make_unique<EncryptionEngine>();
        keyManager = std::make_unique<KeyManager>();
        quantumCrypto = std::make_unique<QuantumResistant>();
        stealthCrypto = std::make_unique<StealthCrypto>();
    }

    void displayBanner() {
        std::cout << R"(
╔══════════════════════════════════════════════════════════════╗
║                Advanced Encryption Toolkit                   ║
║              Military-Grade Security Suite                   ║
╠══════════════════════════════════════════════════════════════╣
║  🔐 AES-256/ChaCha20/Serpent Encryption                     ║
║  🛡️  Quantum-Resistant Algorithms                           ║
║  🔑 Advanced Key Management                                  ║
║  👻 Stealth & Anti-Forensics                               ║
║  ⚡ Hardware-Accelerated Crypto                             ║
╚══════════════════════════════════════════════════════════════╝
        )" << std::endl;
    }

    void encryptFile(const std::string& inputFile, const std::string& outputFile, 
                     const std::string& algorithm, const std::string& keyFile) {
        std::cout << "🔐 Encrypting: " << inputFile << std::endl;
        
        auto start = std::chrono::high_resolution_clock::now();
        
        // Load or generate key
        std::vector<uint8_t> key;
        if (!keyFile.empty() && fs::exists(keyFile)) {
            key = keyManager->loadKey(keyFile);
        } else {
            key = keyManager->generateKey(algorithm);
            if (!keyFile.empty()) {
                keyManager->saveKey(key, keyFile);
                std::cout << "🔑 Key saved to: " << keyFile << std::endl;
            }
        }

        // Perform encryption
        bool success = false;
        if (algorithm == "aes256") {
            success = engine->encryptFileAES256(inputFile, outputFile, key);
        } else if (algorithm == "chacha20") {
            success = engine->encryptFileChaCha20(inputFile, outputFile, key);
        } else if (algorithm == "serpent") {
            success = engine->encryptFileSerpent(inputFile, outputFile, key);
        } else if (algorithm == "quantum") {
            success = quantumCrypto->encryptFile(inputFile, outputFile, key);
        } else if (algorithm == "stealth") {
            success = stealthCrypto->encryptWithSteganography(inputFile, outputFile, key);
        }

        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

        if (success) {
            std::cout << "✅ Encryption completed in " << duration.count() << "ms" << std::endl;
            displayFileInfo(outputFile);
        } else {
            std::cout << "❌ Encryption failed!" << std::endl;
        }
    }

    void decryptFile(const std::string& inputFile, const std::string& outputFile,
                     const std::string& algorithm, const std::string& keyFile) {
        std::cout << "🔓 Decrypting: " << inputFile << std::endl;

        if (keyFile.empty() || !fs::exists(keyFile)) {
            std::cout << "❌ Key file required for decryption!" << std::endl;
            return;
        }

        auto start = std::chrono::high_resolution_clock::now();

        std::vector<uint8_t> key = keyManager->loadKey(keyFile);

        bool success = false;
        if (algorithm == "aes256") {
            success = engine->decryptFileAES256(inputFile, outputFile, key);
        } else if (algorithm == "chacha20") {
            success = engine->decryptFileChaCha20(inputFile, outputFile, key);
        } else if (algorithm == "serpent") {
            success = engine->decryptFileSerpent(inputFile, outputFile, key);
        } else if (algorithm == "quantum") {
            success = quantumCrypto->decryptFile(inputFile, outputFile, key);
        } else if (algorithm == "stealth") {
            success = stealthCrypto->decryptFromSteganography(inputFile, outputFile, key);
        }

        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

        if (success) {
            std::cout << "✅ Decryption completed in " << duration.count() << "ms" << std::endl;
        } else {
            std::cout << "❌ Decryption failed!" << std::endl;
        }
    }

    void generateKeyPair(const std::string& algorithm, const std::string& outputDir) {
        std::cout << "🔑 Generating key pair for: " << algorithm << std::endl;

        auto keyPair = keyManager->generateKeyPair(algorithm);
        
        std::string privateKeyFile = outputDir + "/private_key.pem";
        std::string publicKeyFile = outputDir + "/public_key.pem";

        keyManager->savePrivateKey(keyPair.first, privateKeyFile);
        keyManager->savePublicKey(keyPair.second, publicKeyFile);

        std::cout << "✅ Private key: " << privateKeyFile << std::endl;
        std::cout << "✅ Public key: " << publicKeyFile << std::endl;
    }

    void benchmarkAlgorithms(const std::string& testFile) {
        std::cout << "⚡ Benchmarking encryption algorithms..." << std::endl;
        
        std::vector<std::string> algorithms = {"aes256", "chacha20", "serpent", "quantum"};
        
        for (const auto& algo : algorithms) {
            std::cout << "\n🔬 Testing " << algo << ":" << std::endl;
            
            auto key = keyManager->generateKey(algo);
            std::string encFile = "bench_" + algo + ".enc";
            std::string decFile = "bench_" + algo + "_dec.txt";

            // Encryption benchmark
            auto start = std::chrono::high_resolution_clock::now();
            bool encSuccess = false;
            
            if (algo == "aes256") {
                encSuccess = engine->encryptFileAES256(testFile, encFile, key);
            } else if (algo == "chacha20") {
                encSuccess = engine->encryptFileChaCha20(testFile, encFile, key);
            } else if (algo == "serpent") {
                encSuccess = engine->encryptFileSerpent(testFile, encFile, key);
            } else if (algo == "quantum") {
                encSuccess = quantumCrypto->encryptFile(testFile, encFile, key);
            }

            auto encEnd = std::chrono::high_resolution_clock::now();
            auto encDuration = std::chrono::duration_cast<std::chrono::microseconds>(encEnd - start);

            // Decryption benchmark
            start = std::chrono::high_resolution_clock::now();
            bool decSuccess = false;
            
            if (algo == "aes256") {
                decSuccess = engine->decryptFileAES256(encFile, decFile, key);
            } else if (algo == "chacha20") {
                decSuccess = engine->decryptFileChaCha20(encFile, decFile, key);
            } else if (algo == "serpent") {
                decSuccess = engine->decryptFileSerpent(encFile, decFile, key);
            } else if (algo == "quantum") {
                decSuccess = quantumCrypto->decryptFile(encFile, decFile, key);
            }

            auto decEnd = std::chrono::high_resolution_clock::now();
            auto decDuration = std::chrono::duration_cast<std::chrono::microseconds>(decEnd - start);

            // Calculate throughput
            uintmax_t fileSize = fs::file_size(testFile);
            double encThroughput = (double)fileSize / encDuration.count(); // MB/s
            double decThroughput = (double)fileSize / decDuration.count(); // MB/s

            std::cout << "  Encryption: " << encDuration.count() << "μs (" 
                      << std::fixed << std::setprecision(2) << encThroughput << " MB/s)" << std::endl;
            std::cout << "  Decryption: " << decDuration.count() << "μs (" 
                      << std::fixed << std::setprecision(2) << decThroughput << " MB/s)" << std::endl;

            // Cleanup
            fs::remove(encFile);
            fs::remove(decFile);
        }
    }

    void stealthEncrypt(const std::string& inputFile, const std::string& coverImage, 
                       const std::string& outputFile, const std::string& keyFile) {
        std::cout << "👻 Stealth encryption with steganography..." << std::endl;

        std::vector<uint8_t> key;
        if (!keyFile.empty() && fs::exists(keyFile)) {
            key = keyManager->loadKey(keyFile);
        } else {
            key = keyManager->generateKey("aes256");
            if (!keyFile.empty()) {
                keyManager->saveKey(key, keyFile);
            }
        }

        bool success = stealthCrypto->hideEncryptedData(inputFile, coverImage, outputFile, key);
        
        if (success) {
            std::cout << "✅ Data hidden successfully in: " << outputFile << std::endl;
            std::cout << "🔍 File appears as normal image, encrypted data is hidden" << std::endl;
        } else {
            std::cout << "❌ Stealth encryption failed!" << std::endl;
        }
    }

    void analyzeEntropy(const std::string& inputFile) {
        std::cout << "📊 Analyzing file entropy..." << std::endl;
        
        double entropy = engine->calculateEntropy(inputFile);
        std::cout << "Entropy: " << std::fixed << std::setprecision(6) << entropy << " bits/byte" << std::endl;
        
        if (entropy > 7.9) {
            std::cout << "🔐 High entropy - likely encrypted or compressed" << std::endl;
        } else if (entropy > 6.0) {
            std::cout << "📝 Medium entropy - mixed content" << std::endl;
        } else {
            std::cout << "📄 Low entropy - likely plain text or structured data" << std::endl;
        }
    }

private:
    void displayFileInfo(const std::string& filename) {
        if (fs::exists(filename)) {
            uintmax_t size = fs::file_size(filename);
            std::cout << "📁 Output file: " << filename << " (" << size << " bytes)" << std::endl;
        }
    }
};

int main(int argc, char* argv[]) {
    AdvancedEncryptionToolkit toolkit;
    toolkit.displayBanner();

    po::options_description desc("Options");
    desc.add_options()
        ("help,h", "Show help message")
        ("encrypt,e", "Encrypt mode")
        ("decrypt,d", "Decrypt mode")
        ("generate,g", "Generate key pair")
        ("benchmark,b", "Benchmark algorithms")
        ("stealth,s", "Stealth encryption with steganography")
        ("entropy,n", "Analyze file entropy")
        ("input,i", po::value<std::string>(), "Input file")
        ("output,o", po::value<std::string>(), "Output file")
        ("key,k", po::value<std::string>(), "Key file")
        ("algorithm,a", po::value<std::string>()->default_value("aes256"), 
         "Algorithm (aes256, chacha20, serpent, quantum, stealth)")
        ("cover,c", po::value<std::string>(), "Cover image for steganography")
        ("keydir", po::value<std::string>()->default_value("./keys"), "Key directory");

    po::variables_map vm;
    
    try {
        po::store(po::parse_command_line(argc, argv, desc), vm);
        po::notify(vm);

        if (vm.count("help")) {
            std::cout << desc << std::endl;
            return 0;
        }

        if (vm.count("encrypt")) {
            if (!vm.count("input") || !vm.count("output")) {
                std::cout << "❌ Input and output files required for encryption!" << std::endl;
                return 1;
            }
            toolkit.encryptFile(vm["input"].as<std::string>(), 
                              vm["output"].as<std::string>(),
                              vm["algorithm"].as<std::string>(),
                              vm.count("key") ? vm["key"].as<std::string>() : "");
        }
        else if (vm.count("decrypt")) {
            if (!vm.count("input") || !vm.count("output") || !vm.count("key")) {
                std::cout << "❌ Input file, output file, and key required for decryption!" << std::endl;
                return 1;
            }
            toolkit.decryptFile(vm["input"].as<std::string>(),
                              vm["output"].as<std::string>(),
                              vm["algorithm"].as<std::string>(),
                              vm["key"].as<std::string>());
        }
        else if (vm.count("generate")) {
            toolkit.generateKeyPair(vm["algorithm"].as<std::string>(),
                                  vm["keydir"].as<std::string>());
        }
        else if (vm.count("benchmark")) {
            if (!vm.count("input")) {
                std::cout << "❌ Input file required for benchmarking!" << std::endl;
                return 1;
            }
            toolkit.benchmarkAlgorithms(vm["input"].as<std::string>());
        }
        else if (vm.count("stealth")) {
            if (!vm.count("input") || !vm.count("cover") || !vm.count("output")) {
                std::cout << "❌ Input file, cover image, and output file required!" << std::endl;
                return 1;
            }
            toolkit.stealthEncrypt(vm["input"].as<std::string>(),
                                 vm["cover"].as<std::string>(),
                                 vm["output"].as<std::string>(),
                                 vm.count("key") ? vm["key"].as<std::string>() : "");
        }
        else if (vm.count("entropy")) {
            if (!vm.count("input")) {
                std::cout << "❌ Input file required for entropy analysis!" << std::endl;
                return 1;
            }
            toolkit.analyzeEntropy(vm["input"].as<std::string>());
        }
        else {
            std::cout << "❌ Please specify an operation. Use --help for options." << std::endl;
            return 1;
        }

    } catch (const std::exception& e) {
        std::cerr << "❌ Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
