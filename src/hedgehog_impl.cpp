#include "../include/launch_config.h"

#include "../include/hedgehog_impl.h"

namespace launch {
	bool hedgehog_opersign::operator==(const hedgehog_opersign& other) const {
		return lhs == other.lhs && oper == other.oper && rhs == other.rhs;
	}

	void hedgehog_registry::regtype_output(std::type_index key, output_func_t func) {
		output_reg[key] = func;
	}

	void hedgehog_registry::regtype_input(std::type_index key, input_func_t func) {
		input_reg[key] = func;
	}

	void hedgehog_registry::regtype_oper(hedgehog_opersign key, oper_func_t func) {
		oper_reg[key] = func;
	}

	extra_registries operator|(extra_registries lhs, extra_registries rhs) {
		return static_cast<extra_registries>(
			static_cast<std::underlying_type_t<extra_registries>>(lhs) |
			static_cast<std::underlying_type_t<extra_registries>>(rhs)
		);
	}

	extra_registries operator&(extra_registries lhs, extra_registries rhs) {
		return static_cast<extra_registries>(
			static_cast<std::underlying_type_t<extra_registries>>(lhs) &
			static_cast<std::underlying_type_t<extra_registries>>(rhs)
		);
	}

	hedgehog_registry::hedgehog_registry(extra_registries extras) {
		if (static_cast<bool>(extras & extra_registries::basic)) {
			regtype_helper<
				signed char, short, int, long long,
				unsigned char, unsigned short, unsigned int, unsigned long long,
				float, double,
				bool, char,
				const char*, std::string
			>();
			regtype_input_helper<
				signed char, short, int, long long,
				unsigned char, unsigned short, unsigned int, unsigned long long,
				float, double,
				bool, char,
				std::string
			>();
			regtype_helper<std::chrono::year_month_day, std::chrono::hh_mm_ss<std::chrono::milliseconds>>();
		}
		if (static_cast<bool>(extras & extra_registries::escseq_extra)) {
			regtype_helper<escseq_manip, style_manip, reset_endl>();
		}
		if (static_cast<bool>(extras & extra_registries::leisure_extra)) {
			regtype_helper<leisure::arint, leisure::arrat, leisure::genev>();
			regtype_input_helper<leisure::arint, leisure::arrat, leisure::genev>();
		}
	}

	output_reg_t::const_iterator hedgehog_registry::output_func_it(std::type_index key) const {
		return output_reg.find(key);
	}

	input_reg_t::const_iterator hedgehog_registry::input_func_it(std::type_index key) const {
		return input_reg.find(key);
	}

	oper_reg_t::const_iterator hedgehog_registry::oper_func_it(hedgehog_opersign key) const {
		return oper_reg.find(key);
	}
	
	output_reg_t::const_iterator hedgehog_registry::output_reg_end() const {
		return output_reg.end();
	}

	input_reg_t::const_iterator hedgehog_registry::input_reg_end() const {
		return input_reg.end();
	}

	oper_reg_t::const_iterator hedgehog_registry::oper_reg_end() const {
		return oper_reg.end();
	}

	hedgehog_registry common_hreg(
		extra_registries::basic
#if !defined(LAUNCH_NO_ESCSEQ)
		| extra_registries::escseq_extra
#endif
#if defined(LAUNCH_EXPERIMENTAL)
		| extra_registries::leisure_extra
#endif
	);

	hedgehog_elemproxy& hedgehog_elemproxy::operator+=(const hedgehog_elemproxy& other) {
		const std::any& other_value = other.value_;
		if (!other_value.has_value()) {
			throw std::invalid_argument("hedgehog_elemproxy::operator+=: other_value.has_value() == false");
		}
		const std::type_info& type0 = value_.type();
		const std::type_info& type1 = other_value.type();
		oper_reg_t::const_iterator func_it = registry->oper_func_it({ type0, hedgehog_opertype::add, type1 });
		if (func_it != registry->oper_reg_end()) {
			value_ = (func_it->second)(value_, other_value);
			return *this;
		}
		throw std::runtime_error(
			std::string("hedgehog_elemproxy::operator+=: no such operator registered between type0 (mangled name: ") +
			type0.name() +
			") and type1 (mangled name: "
			+ type1.name() +
			")"
		);
	}

	hedgehog_elemproxy& hedgehog_elemproxy::operator-=(const hedgehog_elemproxy& other) {
		const std::any& other_value = other.value_;
		if (!other_value.has_value()) {
			throw std::invalid_argument("hedgehog_elemproxy::operator-=: other_value.has_value() == false");
		}
		const std::type_info& type0 = value_.type();
		const std::type_info& type1 = other_value.type();
		oper_reg_t::const_iterator func_it = registry->oper_func_it({ type0, hedgehog_opertype::sub, type1 });
		if (func_it != registry->oper_reg_end()) {
			value_ = (func_it->second)(value_, other_value);
			return *this;
		}
		throw std::runtime_error(
			std::string("hedgehog_elemproxy::operator-=: no such operator registered between type0 (mangled name: ") +
			type0.name() +
			") and type1 (mangled name: " +
			type1.name() +
			")"
		);
	}

	hedgehog_elemproxy& hedgehog_elemproxy::operator*=(const hedgehog_elemproxy& other) {
		const std::any& other_value = other.value_;
		if (!other_value.has_value()) {
			throw std::invalid_argument("hedgehog_elemproxy::operator*=: other_value.has_value() == false");
		}
		const std::type_info& type0 = value_.type();
		const std::type_info& type1 = other_value.type();
		oper_reg_t::const_iterator func_it = registry->oper_func_it({ type0, hedgehog_opertype::mul, type1 });
		if (func_it != registry->oper_reg_end()) {
			value_ = (func_it->second)(value_, other_value);
			return *this;
		}
		throw std::runtime_error(
			std::string("hedgehog_elemproxy::operator*=: no such operator registered between type0 (mangled name: ") +
			type0.name() +
			") and type1 (mangled name: " +
			type1.name() +
			")"
		);
	}

	hedgehog_elemproxy& hedgehog_elemproxy::operator/=(const hedgehog_elemproxy& other) {
		const std::any& other_value = other.value_;
		if (!other_value.has_value()) {
			throw std::invalid_argument("hedgehog_elemproxy::operator/=: other_value.has_value() == false");
		}
		const std::type_info& type0 = value_.type();
		const std::type_info& type1 = other_value.type();
		oper_reg_t::const_iterator func_it = registry->oper_func_it({ type0, hedgehog_opertype::div, type1 });
		if (func_it != registry->oper_reg_end()) {
			value_ = (func_it->second)(value_, other_value);
			return *this;
		}
		throw std::runtime_error(
			std::string("hedgehog_elemproxy::operator/=: no such operator registered between type0 (mangled name: ") +
			type0.name() +
			") and type1 (mangled name: " +
			type1.name() +
			")"
		);
	}

	hedgehog_elemproxy& hedgehog_elemproxy::operator%=(const hedgehog_elemproxy& other) {
		const std::any& other_value = other.value_;
		if (!other_value.has_value()) {
			throw std::invalid_argument("hedgehog_elemproxy::operator%=: other_value.has_value() == false");
		}
		const std::type_info& type0 = value_.type();
		const std::type_info& type1 = other_value.type();
		oper_reg_t::const_iterator func_it = registry->oper_func_it({ type0, hedgehog_opertype::mod, type1 });
		if (func_it != registry->oper_reg_end()) {
			value_ = (func_it->second)(value_, other_value);
			return *this;
		}
		throw std::runtime_error(
			std::string("hedgehog_elemproxy::operator%=: no such operator registered between type0 (mangled name: ") +
			type0.name() +
			") and type1 (mangled name: " +
			type1.name() +
			")"
		);
	}

	hedgehog_elemproxy& hedgehog_elemproxy::operator++() {
		*this += 1;
		return *this;
	}

	hedgehog_elemproxy hedgehog_elemproxy::operator++(int) {
		hedgehog_elemproxy temp = *this;
		++*this;
		return temp;
	}

	hedgehog_elemproxy& hedgehog_elemproxy::operator--() {
		*this -= 1;
		return *this;
	}

	hedgehog_elemproxy hedgehog_elemproxy::operator--(int) {
		hedgehog_elemproxy temp = *this;
		--*this;
		return temp;
	}

	const std::type_info& hedgehog_elemproxy::type() const {
		return value_.type();
	}

	void hedgehog_elemproxy::rebind(hedgehog_registry& new_reg) {
		registry = &new_reg;
	}

	std::ostream& operator<<(std::ostream& out, const hedgehog_elemproxy& proxy) {
		const std::any& proxy_value = proxy.value_;
		if (!proxy_value.has_value()) {
			throw std::runtime_error("operator<<(std::ostream&, const hedgehog_elemproxy&): proxy_value.has_value() == false");
		}
		const std::type_info& type = proxy_value.type();
		output_reg_t::const_iterator func_it = proxy.registry->output_func_it(type);
		if (func_it != proxy.registry->output_reg_end()) {
			return (func_it->second)(out, proxy_value);
		}
		throw std::runtime_error(
			std::string("operator<<(std::ostream&, const hedgehog_elemproxy&): unknown type (mangled name: ") +
			type.name() +
			")"
		);
	}

	std::istream& operator>>(std::istream& in, const hedgehog_elemproxy& proxy) {
		const std::any& proxy_value = proxy.value_;
		if (!proxy_value.has_value()) {
			throw std::runtime_error("operator>>(std::istream&, hedgehog_elemproxy&): proxy_value.has_value() == false");
		}
		const std::type_info& type = proxy_value.type();
		input_reg_t::const_iterator func_it = proxy.registry->input_func_it(type);
		if (func_it != proxy.registry->input_reg_end()) {
			return (func_it->second)(in, proxy_value);
		}
		throw std::runtime_error(
			std::string("operator>>(std::istream&, hedgehog_elemproxy&): unknown type (mangled name: ") +
			type.name() +
			")"
		);
	}

	void rebind_all(hedgehog& cont, hedgehog_registry& new_reg) {
		for (hedgehog_elemproxy& elem : cont) {
			elem.rebind(new_reg);
		}
	}
}