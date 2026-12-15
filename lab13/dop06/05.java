interface Printable {
    void print();
}

interface Discountable {
    double getDiscountPrice(double percent);
}

class Product implements Printable, Discountable {
    private String name;
    private double price;

    public Product(String name, double price) {
        this.name = name;
        this.price = price;
    }

    @Override
    public void print() {
        System.out.println("Product: " + name + ", price: " + price);
    }

    @Override
    public double getDiscountPrice(double percent) {
        return price * (1.0 - percent / 100.0);
    }
}

public class Main {
    public static void main(String[] args) {
        Product item = new Product("Laptop", 1000.0);

        // Работа с объектом через ссылки разных интерфейсов
        Printable p = item;
        Discountable d = item;

        p.print();
        System.out.println("With 15% discount: " + d.getDiscountPrice(15));
    }
}
