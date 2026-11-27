#pragma once

#include <functional>
#include <iostream>
#include <string>

#if !defined(LAUNCH_NO_HEDGEHOG)
#include "hedgehog.h"
#include <stdexcept>
#include <type_traits>
#include <unordered_map>
#endif

#if !defined(LAUNCH_NO_ESCSEQ)
#include "escseq.h"
#endif

namespace launch {
	extern std::reference_wrapper<std::ostream> default_out;

	void fmtout_raw(const std::string& fmt, std::ostream& out = default_out);

	extern std::reference_wrapper<std::istream> default_in;

	void fmtin_line(std::string& str, std::istream& in = default_in);

#if !defined(LAUNCH_NO_HEDGEHOG)
	std::string fmtstr(
		const std::string& fmt, const hedgehog& cont = {},
		std::ios_base::fmtflags flags = std::ios_base::skipws | std::ios_base::dec
	);

	void fmtout(const std::string& fmt, const hedgehog& cont = {}, std::ostream& out = default_out);

	template <writable T>
	void fmtout(const T& x, std::ostream& out = default_out) {
		out << x;
	}

	template <readable... Ts>
	hedgehog pack(Ts&... args) {
		hedgehog cont;
		(cont.push_back(std::ref(args)), ...);
		return cont;
	}

	void fmtin(const std::string& fmt, const hedgehog& cont, std::istream& in = default_in);

	template <readable T>
	void fmtin(T& x, std::istream& in = default_in) {
		in >> x;
	}

	enum class log_level : unsigned char {
		trace = 0,
		debug = 1,
		info  = 2,
		warn  = 3,
		error = 4,
		fatal = 5
	};

	extern const std::unordered_map<log_level, std::string> level_to_str_plain;

	extern std::reference_wrapper<std::ostream> default_log_plain;

	void fmtlog_impl(
		const std::string& fmt, log_level level, const hedgehog& cont, std::ostream& log,
		const std::unordered_map<log_level, std::string>& level_to_str
	);

	void fmtlog_plain(const std::string& fmt, log_level level, const hedgehog& cont = {}, std::ostream& log = default_log_plain);

#if !defined(LAUNCH_NO_ESCSEQ)
	extern const std::unordered_map<log_level, std::string> level_to_str_rich;

	extern std::reference_wrapper<std::ostream> default_log_rich;

	void fmtlog_rich(const std::string& fmt, log_level level, const hedgehog& cont = {}, std::ostream& log = default_log_rich);

	void fmtlog_both(
		const std::string& fmt, log_level level, const hedgehog& cont = {},
		std::ostream& log_plain = default_log_plain, std::ostream& log_rich = default_log_rich
	);
#endif
#endif
}