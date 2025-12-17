CREATE TABLE products_dim(
	product_id INT PRIMARY KEY NOT NULL,
	product_name TEXT NOT NULL,
	category TEXT NOT NULL,
	price DECIMAL(10,2)
);

CREATE TABLE customers_dim(
	customer_id INT PRIMARY KEY NOT NULL,
	customer_name TEXT NOT NULL,
	region TEXT NOT NULL
);

CREATE TABLE time_dim(
	time_id INT PRIMARY KEY NOT NULL,
	year INT NOT NULL,
	quarter INT NOT NULL,
	month INT NOT NULL,
	day INT NOT NULL,
	day_of_week TEXT
);

CREATE TABLE sales_fact(
	sale_id INT PRIMARY KEY NOT NULL,
	sale_date DATE NOT NULL,
	product_id INT NOT NULL,
	FOREIGN KEY (product_id) REFERENCES products_dim(product_id),
	customer_id INT NOT NULL,
	FOREIGN KEY (customer_id) REFERENCES customers_dim(customer_id),
	quantity INT NOT NULL CHECK(quantity > 0),
	amount DECIMAL(11,2) NOT NULL CHECK(amount > 0)
);


CREATE INDEX idx_sales_fact_product ON sales_fact(product_id);
CREATE INDEX idx_sales_fact_customer ON sales_fact(customer_id);
CREATE INDEX idx_sales_fact_date ON sales_fact(sale_date);
CREATE INDEX idx_products_dim_category ON products_dim(category);
CREATE INDEX idx_customers_dim_region ON customers_dim(region);