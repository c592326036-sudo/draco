// Copyright 2016 The Draco Authors.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//      http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
//
#include "draco/core/data_buffer.h"

#include <algorithm>
#include <cstdint>
#include <limits>

namespace draco {

DataBuffer::DataBuffer() = default;

bool DataBuffer::Update(const void* data, int64_t size) {
  const int64_t offset = 0;
  return this->Update(data, size, offset);
}

bool DataBuffer::Update(const void* data, int64_t size, int64_t offset) {
  if (size < 0 || offset < 0 ||
      size > std::numeric_limits<int64_t>::max() - offset) {
    return false;
  }
  const uint64_t required_size =
      static_cast<uint64_t>(size) + static_cast<uint64_t>(offset);
  if (required_size >
          static_cast<uint64_t>(std::numeric_limits<size_t>::max()) ||
      required_size > static_cast<uint64_t>(data_.max_size())) {
    return false;
  }
  const size_t new_size = static_cast<size_t>(required_size);
  if (data == nullptr) {
    // If no data is provided, just resize the buffer.
    data_.resize(new_size);
  } else {
    if (new_size > data_.size()) {
      data_.resize(new_size);
    }
    if (size > 0) {
      const uint8_t* const byte_data = static_cast<const uint8_t*>(data);
      std::copy(byte_data, byte_data + size, data_.data() + offset);
    }
  }
  descriptor_.buffer_update_count++;
  return true;
}

void DataBuffer::Resize(int64_t size) {
  if (size < 0 ||
      static_cast<uint64_t>(size) >
          static_cast<uint64_t>(std::numeric_limits<size_t>::max()) ||
      static_cast<uint64_t>(size) > static_cast<uint64_t>(data_.max_size())) {
    return;
  }
  data_.resize(static_cast<size_t>(size));
  descriptor_.buffer_update_count++;
}

void DataBuffer::WriteDataToStream(std::ostream& stream) {
  if (data_.empty()) {
    return;
  }
  stream.write(reinterpret_cast<char*>(data_.data()), data_.size());
}

}  // namespace draco
