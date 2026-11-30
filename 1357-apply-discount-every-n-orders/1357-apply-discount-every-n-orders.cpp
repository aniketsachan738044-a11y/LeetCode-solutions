class Cashier {
    int n, discount, count;
    vector<int> price;  // price[id], IDs are at most 200
public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        count = 0;
        price.assign(201, 0);
        for (int i = 0; i < products.size(); i++)
            price[products[i]] = prices[i];
    }

    double getBill(vector<int> product, vector<int> amount) {
        count++;
        double bill = 0;
        for (int j = 0; j < product.size(); j++)
            bill += (double)price[product[j]] * amount[j];
        if (count % n == 0)
            bill *= (100.0 - discount) / 100.0;
        return bill;
    }
};