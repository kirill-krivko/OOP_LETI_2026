#ifndef BOUNDED_VALUE_H_
#define BOUNDED_VALUE_H_

class BoundedValue {
public:
	explicit BoundedValue(int maximum);

	int GetCurrent() const;
	int GetMaximum() const;
	bool IsEmpty() const;

	void Increase(int amount);
	void Decrease(int amount);

	void RaiseMaximum(int amount);

private:
	void CheckAmount(int amount) const;

	int current_;
	int maximum_;
};

#endif
