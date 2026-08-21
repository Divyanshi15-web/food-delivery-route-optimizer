USE food_delivery_system;

INSERT INTO users (full_name, email, phone, latitude, longitude, graph_node_id) VALUES
('Rahul Sharma', 'rahul.sharma@example.com', '9876543210', 28.4595, 77.0266, 5),
('Priya Verma', 'priya.verma@example.com', '9876543211', 28.4601, 77.0300, 6),
('Aman Gupta', 'aman.gupta@example.com', '9876543212', 28.4550, 77.0210, 7);

INSERT INTO restaurants (name, cuisine_type, latitude, longitude, graph_node_id, avg_prep_time_minutes, is_active) VALUES
('Domino''s Pizza - Sector 15', 'Fast Food', 28.4580, 77.0250, 0, 15, TRUE),
('Punjabi Tadka', 'North Indian', 28.4610, 77.0290, 1, 25, TRUE);

INSERT INTO delivery_agents (full_name, phone, vehicle_type, current_node_id, is_available) VALUES
('Suresh Kumar', '9123456780', 'bike', 2, TRUE),
('Vikram Singh', '9123456781', 'scooter', 3, FALSE);

INSERT INTO menu_items (restaurant_id, item_name, price) VALUES
(1, 'Margherita Pizza', 249.00),
(1, 'Farmhouse Pizza', 349.00),
(2, 'Butter Chicken', 320.00),
(2, 'Paneer Tikka', 280.00);

INSERT INTO orders (user_id, restaurant_id, agent_id, order_status, order_total, computed_route_time_minutes, placed_at, delivered_at) VALUES
(1, 1, 1, 'delivered', 249.00, 13, '2026-08-10 12:30:00', '2026-08-10 12:48:00'),
(2, 2, 1, 'delivered', 600.00, 18, '2026-08-12 19:00:00', '2026-08-12 19:25:00'),
(3, 1, NULL, 'placed', 349.00, NULL, '2026-08-18 09:00:00', NULL);

INSERT INTO order_items (order_id, item_id, quantity, subtotal) VALUES
(1, 1, 1, 249.00),
(2, 3, 1, 320.00),
(2, 4, 1, 280.00),
(3, 2, 1, 349.00);

INSERT INTO graph_edges (from_node_id, to_node_id, weight_minutes, is_bidirectional) VALUES
(0, 1, 4, TRUE),
(0, 2, 2, TRUE),
(1, 3, 5, TRUE),
(2, 1, 1, TRUE),
(2, 3, 8, TRUE),
(2, 4, 10, TRUE),
(3, 4, 2, TRUE),
(3, 5, 6, TRUE),
(4, 5, 3, TRUE);

USE food_delivery_system;

SELECT
    da.agent_id,
    da.full_name,
    COUNT(o.order_id) AS deliveries_completed,
    ROUND(AVG(TIMESTAMPDIFF(MINUTE, o.placed_at, o.delivered_at)), 2) AS avg_actual_minutes,
    ROUND(AVG(o.computed_route_time_minutes), 2) AS avg_estimated_minutes
FROM delivery_agents da
JOIN orders o ON da.agent_id = o.agent_id
WHERE o.order_status = 'delivered'
  AND o.delivered_at IS NOT NULL
GROUP BY da.agent_id, da.full_name
HAVING deliveries_completed >= 1
ORDER BY avg_actual_minutes ASC;

USE food_delivery_system;

SELECT
    DATE(placed_at) AS order_date,
    COUNT(*) AS total_orders,
    SUM(order_total) AS daily_revenue
FROM orders
WHERE placed_at >= (CURDATE() - INTERVAL 30 DAY)
GROUP BY DATE(placed_at)
ORDER BY order_date ASC;

USE food_delivery_system;

SELECT
    mi.item_name,
    r.name AS restaurant_name,
    SUM(oi.quantity) AS total_units_sold,
    SUM(oi.subtotal) AS total_revenue
FROM order_items oi
JOIN menu_items mi   ON oi.item_id = mi.item_id
JOIN restaurants r   ON mi.restaurant_id = r.restaurant_id
GROUP BY mi.item_id, mi.item_name, r.name
ORDER BY total_units_sold DESC
LIMIT 10;

DESCRIBE graph_edges;

SHOW DATABASES;

USE food_delivery_system;
SHOW TABLES;

USE food_delivery_system;
SHOW TABLES;

SHOW TABLES;

USE food_delivery_system;
DESCRIBE graph_edges;

SELECT COUNT(*) FROM graph_edges;

SELECT edge_id, from_node_id, to_node_id, weight_minutes, is_bidirectional
FROM graph_edges;