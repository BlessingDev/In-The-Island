#pragma once

class ItemDirector
{
private:
	std::vector<CItem*> mItems;

	std::vector<CItem*> mReserve;
public:
	~ItemDirector();

	void addItem(CItem*);

	void deleteItem(CItem*);

	void saveData() const;

	void Update(const float&);
};