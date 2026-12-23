// A protobuf 2.6.1 lite message's ByteSize: two optional strings and one optional message.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"

struct Field3Message_1415138E0;
struct Deletable_00000001415115F0;
extern Deletable_00000001415115F0* g_0000000141E11310;   // 0x0000000141E11310
int sub_0000000141514270(const void* pThis);   // 0x0000000141514270

class Object_1415138E0 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline const void* field3() const
    {
        const void* pField = pField3_;
        if (!pField)
            pField = *reinterpret_cast<void**>(reinterpret_cast<char*>(g_0000000141E11310) + 0x48);
        return pField;
    }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    int ByteSize() const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;
    ::google::protobuf::string* field2_;
    void* pField3_;
};

// 0x00000001415138E0
int Object_1415138E0::ByteSize() const
{
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    if (has_field1()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field1());
    }
    if (has_field2()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->field2());
    }
    if (has_field3()) {
      int nField3Size = sub_0000000141514270(this->field3());
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::LengthDelimitedSize(
          nField3Size);
    }
  }
  total_size += unknown_fields().size();

  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
