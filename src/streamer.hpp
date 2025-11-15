#pragma once
#ifndef STREAMER_H
#define STREAMER_H

#include <iostream>
#include <streambuf>
#include <sstream>
#include <string>

// A custom streambuf that discards all output written to it
class NullBuffer : public std::streambuf {
public:
    int overflow(int c) override {
        // Corrected line: Pass the character 'c' to not_eof().
        // Alternatively, you could just return c (which is the actual value
        // that not_eof(c) usually returns).
        return traits_type::not_eof(c);
    }
};

// A class to manage the temporary suppression of a stream (like std::cout)
class StreamSuppressor {
private:
    std::ostream& target_stream;
    std::streambuf* original_buffer;
    NullBuffer null_buffer;

public:
    StreamSuppressor(std::ostream& stream) : target_stream(stream) {
        // 1. Save the original buffer
        original_buffer = target_stream.rdbuf();

        // 2. Replace the stream's buffer with our NullBuffer
        target_stream.rdbuf(&null_buffer);
    }

    // The destructor (RAII) ensures the original buffer is always restored
    ~StreamSuppressor() {
        // 3. Restore the original buffer
        target_stream.rdbuf(original_buffer);
    }

    // Disallow copying and moving
    StreamSuppressor(const StreamSuppressor&) = delete;
    StreamSuppressor& operator=(const StreamSuppressor&) = delete;
};

#endif // STREAMER_H