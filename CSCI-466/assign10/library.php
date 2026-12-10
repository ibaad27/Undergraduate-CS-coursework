<?php
 // function to draw tables
 function draw_table($s_row)
 {
 echo "<table border='1' width = '50%' style='text-align: center'>";
 echo "<tr>";

 // header
 foreach($s_row[0] as $key=>$item)
 {
 echo "<th>$key</th>";
 }

 echo "</tr>";

 foreach($s_row as $row)
 {
 echo "<tr>";

 foreach($row as $item)
 {
 echo "<td>$item</td>";
 }

 echo "</tr>";
 }

 echo "</table>";
 }
 // gather part info
 function part_info($P_nut_rows)
 {
 echo "<br>Product Details:<br><br>";
 while ($row = $P_nut_rows->fetch(PDO::FETCH_ASSOC))
 {
 echo "Name: " . $row['PNAME'] . "<br>";
 echo "Color: " . $row['COLOR'] . "<br>";
 echo "Weight: " . $row['WEIGHT'] . "<br>";
 echo "<br>";
 }
 }

 // gather supplier name
 function supplier_info($SP_nut_rows)
 {
 echo "Supplier Name(s) and Quantity in Stock:<br><br>";
 while ($row = $SP_nut_rows->fetch(PDO::FETCH_ASSOC))
 {
 echo "" . $row['SNAME'] . " : ";
 echo "" . $row['QTY'] . "<br>";
 }
 }
 // gather supplier info
 function supp_info($S_smith_rows)
 {
 while ($row = $S_smith_rows->fetch(PDO::FETCH_ASSOC))
 {
 echo "Name: " . $row['SNAME'] . "<br>";
 echo "Status: " . $row['STATUS'] . "<br>";
 echo "City: " . $row['CITY'] . "<br>";
 }
 }
 
 // grab part and quantity each supplier has
 function part_qty($SP_smith_rows)
 {
 echo "<br> Parts available & Quantity in Stock: <br>";
 while ($row = $SP_smith_rows->fetch(PDO::FETCH_ASSOC))
 {
 echo "" . $row['PNAME'] . " : ";
 echo "" . $row['QTY'] . "<br>";
 }
 }
?>