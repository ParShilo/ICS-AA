#include "count_ones.hpp"

#include <cassert>
#include <iostream>
#include <sstream>
#include <streambuf>
#include <string>

namespace
{

class RecordingBuf : public std::streambuf
{
public:
    explicit RecordingBuf(std::streambuf *source) : source_(source), ch_(0)
    {
    }

    const std::string &recorded() const
    {
        return buffer_;
    }

protected:
    int_type underflow() override
    {
        if (gptr() < egptr())
            return traits_type::to_int_type(*gptr());

        int_type c = source_->sbumpc();
        if (traits_type::eq_int_type(c, traits_type::eof()))
            return traits_type::eof();

        ch_ = traits_type::to_char_type(c);
        buffer_.push_back(ch_);
        setg(&ch_, &ch_, &ch_ + 1);
        return c;
    }

private:
    std::streambuf *source_;
    char ch_;
    std::string buffer_;
};

} // namespace

int main(int argc, char *argv[])
{
    if (argc == 2)
    {
        std::string mode = argv[1];
        if (mode == "--nonrec")
        {
            std::cout << count_ones_nonrec() << '\n';
            return 0;
        }
        if (mode == "--rec")
        {
            std::cout << count_ones_rec() << '\n';
            return 0;
        }
        std::cerr << "Usage: " << argv[0] << " [--nonrec | --rec]\n";
        return 1;
    }

    std::streambuf *orig_buf = std::cin.rdbuf();
    RecordingBuf rec_buf(orig_buf);

    std::cin.rdbuf(&rec_buf);
    int res_nonrec = count_ones_nonrec();

    std::istringstream replay(rec_buf.recorded());
    std::cin.clear();
    std::cin.rdbuf(replay.rdbuf());
    int res_rec = count_ones_rec();

    std::cin.clear();
    std::cin.rdbuf(orig_buf);

    assert(res_nonrec == res_rec);
    std::cout << res_nonrec << '\n';
    return 0;
}