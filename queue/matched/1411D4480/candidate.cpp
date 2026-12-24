// A protobuf 2.6 generated message's ByteSize
// as protoc 2.6.1 writes it (drafted by tools/pbdecode.py from the sizes the original gives each field).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"

class Message_1406A88E0 : public ::google::protobuf::Message
{
public:
    inline bool has_bit0() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
};

__forceinline int Message_1406A88E0::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional fixed32
    if (has_bit0()) {
      total_size += 1 + 4;
    }

  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}

namespace {

// WireFormatLite::MessageSizeNoVirtual<Message_1406A88E0>, out of line in the image; defined here so its registers are known, as LTCG knew them.
// 0x00000001406A88E0
__declspec(noinline) int MessageSize_1406A88E0(const Message_1406A88E0& value)
{
    return ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(value.Message_1406A88E0::ByteSize());
}

}  // namespace

class Message_1411D4480 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_1406A88E0& field_18() const {
      return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_;
    }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1411D4480* default_instance_;   // 0x0000000141D20F78
    int ByteSize() const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1406A88E0* field_18_;   // 0x18
};

// 0x00000001411D4480
int Message_1411D4480::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Message_1406A88E0
    if (has_field_18()) {
      total_size += 1 +
        MessageSize_1406A88E0(this->field_18());
    }

  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
