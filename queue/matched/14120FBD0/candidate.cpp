// WireFormatLite::ReadRepeatedFixedSizePrimitive<float, TYPE_FLOAT> as protobuf 2.6.1 publishes it
// (wire_format_lite_inl.h), out of line; LTCG folded the caller's tag_size 1 and tag 0x15 into the body.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"

namespace google {
namespace protobuf {
template <> void RepeatedField<float>::Reserve(int new_size);   // 0x0000000140A01AA0
}  // namespace protobuf
}  // namespace google

bool sub_00000001406E4260(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x00000001406E4260

static inline bool ReadFloat_14120FBD0(::google::protobuf::io::CodedInputStream* input, float* value)
{
  ::google::protobuf::uint32 temp;
  if (!sub_00000001406E4260(input, &temp)) return false;
  *value = ::google::protobuf::internal::WireFormatLite::DecodeFloat(temp);
  return true;
}

// 0x000000014120FBD0
bool sub_000000014120FBD0(int tag_size, ::google::protobuf::uint32 tag,
                          ::google::protobuf::io::CodedInputStream* input,
                          ::google::protobuf::RepeatedField<float>* values)
{
  using ::google::protobuf::uint8;
  using ::google::protobuf::uint32;
  using ::google::protobuf::internal::WireFormatLite;
  typedef float CType;
  tag_size = 1;
  tag = 0x15;
  CType value;
  if (!ReadFloat_14120FBD0(input, &value)) return false;
  values->Add(value);

  const void* void_pointer;
  int size;
  input->GetDirectBufferPointerInline(&void_pointer, &size);
  if (size > 0) {
    const uint8* buffer = reinterpret_cast<const uint8*>(void_pointer);
    const int per_value_size = tag_size + sizeof(value);

    int elements_available = ::google::protobuf::min(values->Capacity() - values->size(),
                                                     size / per_value_size);
    int num_read = 0;
    while (num_read < elements_available &&
           (buffer = ::google::protobuf::io::CodedInputStream::ExpectTagFromArray(buffer, tag)) != NULL) {
      buffer = WireFormatLite::ReadPrimitiveFromArray<CType, WireFormatLite::TYPE_FLOAT>(buffer, &value);
      values->AddAlreadyReserved(value);
      ++num_read;
    }
    const int read_bytes = num_read * per_value_size;
    if (read_bytes > 0) {
      input->Skip(read_bytes);
    }
  }
  return true;
}
