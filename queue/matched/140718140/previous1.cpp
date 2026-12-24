// WireFormatLite::WriteMessageNoVirtualToArray for a protobuf 2.6 generated message, out of line: the tag, the
// cached size as a varint, then the message's own SerializeWithCachedSizesToArray (0x1407516D0, a tail call).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_array_ltcg.h"
#include "google/protobuf/wire_format.h"

class Message_141293530 : public ::google::protobuf::Message
{
public:
    inline int GetCachedSize() const { return _cached_size_; }
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;   // 0x00000001407516D0
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
};

namespace google {
namespace protobuf {
namespace internal {

template <>
// 0x0000000140718140
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141293530>(int field_number, const Message_141293530& value, uint8* target)
{
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_141293530::GetCachedSize(), target);
  return value.Message_141293530::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
