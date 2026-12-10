<html>
 <head><title>Syed Mohammed Ibaad Ul Haq </title></head>
 <body>
 <h1>CSCI 466 Assignment 10</h1>
 <?php
 $username = getenv("DB_USER");
 $password = getenv("DB_PASSWORD");
 
 try
 {
 $dsn = getenv("DB_DSN");dbname=";
 $pdo = new PDO($dsn, $username, $password);
 }
 catch(PDOexception $e)
 {
 echo "Connection to database failed: " . $e->getMessage();
 }
 // show suppliers and all their details
 $S_sql = "SELECT * FROM S;";
 $S_table = $pdo->query($S_sql);
 // show parts and all of their details
 $P_sql = "SELECT * FROM P;";
 $P_table = $pdo->query($P_sql);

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

 <!-- There must be a way to show all of the suppliers and theri details. Show them neatly in a table-->
 <?php
 echo "<h2>Suppliers</h2>";
 // Query S_table and draw_table using draw_table function in library
 $s_row = $S_table->fetchAll(PDO::FETCH_ASSOC);
 draw_table($s_row);
 echo "<h2>Parts</h2>";
 // Query P_table and draw_table using draw_table function in library
 $p_row = $P_table->fetchAll(PDO::FETCH_ASSOC);
 draw_table($p_row);
 ?>
 <!--There must be a form that allows users to select a part and see everyone who supplies that part, along wiht how many of that part they
have available. The other information on the part
 chosen should be shown as well-->
 <form method="POST" action="">
 <p>
 <h3>Select a part to view details</h3>
 <input type="radio" name="parts" value="Nut">Nut
 <input type="radio" name="parts" value="Bolt">Bolt
 <input type="radio" name="parts" value="Screw">Screw
 <input type="radio" name="parts" value="Cam">Cam
 <input type="radio" name="parts" value="Cog">Cog
 </p>
 <!--submit form to see suppliers-->
 <input type="submit" value="Show suppliers and details"/>
 </form>
 <?php
 // part type to avoid no selection before option is selected
 $part_type = ' ';
 //Show details of parts depending on selected
 if(isset($_POST['parts']))
 {
 $part_type = $_POST['parts'];
 }
 if ($part_type == "Nut")
 {
 $P_nut = "SELECT * FROM P WHERE PNAME = 'Nut'";
 $P_nut_rows = $pdo->query($P_nut);
 $SP_nut = "SELECT DISTINCT S.SNAME, SP.QTY FROM S JOIN SP ON S.S = SP.S WHERE SP.P = 'P1'";
 $SP_nut_rows = $pdo->query($SP_nut);
 supplier_info($SP_nut_rows);
 part_info($P_nut_rows);
 }
 if ($part_type == "Bolt")
 {
 $P_bolt = "SELECT * FROM P WHERE PNAME = 'Bolt'";
 $P_bolt_rows = $pdo->query($P_bolt);

 $SP_bolt = "SELECT DISTINCT S.SNAME, SP.QTY FROM S JOIN SP ON S.S = SP.S WHERE SP.P = 'P2'";
 $SP_bolt_rows = $pdo->query($SP_bolt);
 supplier_info($SP_bolt_rows);
 part_info($P_bolt_rows);
 }
 if ($part_type == "Screw")
 {
 // screw type 1
 echo "Screw Option 1: <br><br>";
 $P_screw = "SELECT * FROM P WHERE PNAME = 'Screw'";
 $P_screw_rows = $pdo->query($P_screw);

 $SP_screw = "SELECT DISTINCT S.SNAME, SP.QTY FROM S JOIN SP ON S.S = SP.S WHERE SP.P = 'P3'";
 $SP_screw_rows = $pdo->query($SP_screw);
 supplier_info($SP_screw_rows);
 part_info($P_screw_rows);
 // screw type 2
 echo "Screw Option 2: <br><br>";
 $P_screw = "SELECT * FROM P WHERE PNAME = 'Screw'";
 $P_screw_rows = $pdo->query($P_screw);

 $SP_screw = "SELECT DISTINCT S.SNAME, SP.QTY FROM S JOIN SP ON S.S = SP.S WHERE SP.P = 'P4'";
 $SP_screw_rows = $pdo->query($SP_screw);
 supplier_info($SP_screw_rows);
 part_info($P_screw_rows);
 }
 if ($part_type == "Cam")
 {
 $P_cam = "SELECT * FROM P WHERE PNAME = 'Cam'";
 $P_cam_rows = $pdo->query($P_cam);

 $SP_cam = "SELECT DISTINCT S.SNAME, SP.QTY FROM S JOIN SP ON S.S = SP.S WHERE SP.P = 'P5'";
 $SP_cam_rows = $pdo->query($SP_cam);
 supplier_info($SP_cam_rows);
 part_info($P_cam_rows);
 }
 if ($part_type == "Cog")
 {
 $P_cog = "SELECT * FROM P WHERE PNAME = 'Cog'";
 $P_cog_rows = $pdo->query($P_cog);

 $SP_cog = "SELECT DISTINCT S.SNAME, SP.QTY FROM S JOIN SP ON S.S = SP.S WHERE SP.P = 'P6'";
 $SP_cog_rows = $pdo->query($SP_cog);

 supplier_info($SP_cog_rows);
 part_info($P_cog_rows);
 }
 ?>
 <!--There must be a form that allows a user to select a supplier and display a list of all the parts they supply and how many of each they
have. Info on them must also
 be displayed -->
 <form method="POST" action="">
 <p>
 <h3>Select Supplier to view Supplied Parts and their Inventory</h3>
 <input type="radio" name="supp" value="Smith">Smith
 <input type="radio" name="supp" value="Jones">Jones
 <input type="radio" name="supp" value="Blake">Blake
 <input type="radio" name="supp" value="Clark">Clark
 <input type="radio" name="supp" value="Adams">Adams
 </p>
 <!--Submit form to see suppliers-->
 <input type="submit" value="Show parts offered"/>
 </form>
 <?php
 $supp_name = ' ';
 if(isset($_POST['supp']))
 {
 $supp_name = $_POST['supp'];
 }
 if ($supp_name == "Smith")
 {
 $S_smith = "SELECT * FROM S WHERE SNAME = 'Smith'";
 $S_smith_rows = $pdo->query($S_smith);
 $SP_smith = "SELECT DISTINCT P.PNAME, SP.QTY FROM P JOIN SP ON P.P = SP.P WHERE SP.S = 'S1'";
 $SP_smith_rows = $pdo->query($SP_smith);
 supp_info($S_smith_rows);
 part_qty($SP_smith_rows);
 }
 if ($supp_name == "Jones")
 {
 $S_jones = "SELECT * FROM S WHERE SNAME = 'Jones'";
 $S_jones_rows = $pdo->query($S_jones);
 $SP_jones = "SELECT DISTINCT P.PNAME, SP.QTY FROM P JOIN SP ON P.P = SP.P WHERE SP.S = 'S2'";
 $SP_jones_rows = $pdo->query($SP_jones);
 supp_info($S_jones_rows);
 part_qty($SP_jones_rows);
 }
 if ($supp_name == "Blake")
 {
 $S_blake = "SELECT * FROM S WHERE SNAME = 'Blake'";
 $S_blake_rows = $pdo->query($S_blake);
 $SP_blake = "SELECT DISTINCT P.PNAME, SP.QTY FROM P JOIN SP ON P.P = SP.P WHERE SP.S = 'S3'";
 $SP_blake_rows = $pdo->query($SP_blake);
 supp_info($S_blake_rows);
 part_qty($SP_blake_rows);
 }
 if ($supp_name == "Clark")
 {
 $S_clark = "SELECT * FROM S WHERE SNAME = 'Clark'";
 $S_clark_rows = $pdo->query($S_clark);
 $SP_clark = "SELECT DISTINCT P.PNAME, SP.QTY FROM P JOIN SP ON P.P = SP.P WHERE SP.S = 'S4'";
 $SP_clark_rows = $pdo->query($SP_clark);
 supp_info($S_clark_rows);
 part_qty($SP_clark_rows);
 }
 if ($supp_name == "Adams")
 {
 $S_adams = "SELECT * FROM S WHERE SNAME = 'Adams'";
 $S_adams_rows = $pdo->query($S_adams);
 $SP_adams = "SELECT DISTINCT P.PNAME, SP.QTY FROM P JOIN SP ON P.P = SP.P WHERE SP.S = 'S5'";
 $SP_adams_rows = $pdo->query($SP_adams);
 supp_info($S_adams_rows);
 part_qty($SP_adams_rows);
 }
 ?>
 <!--There must be a way to select a part and a supplier and “buy” some number of parts from them, reducing the quantity they have left to
supply-->
 <?php
 echo '<form method="POST" action="">';
 echo "<p>";
 echo "<h3>Ready to purchase? Choose your part and supplier.</h3>";
 echo '<label for="parts_pur">Choose your part: </label>';
 echo '<select name="parts_pur" id="parts_purs">';
 echo '<option value="select">Part</option>';
 // Selecting part name
 $P_parts = "SELECT PNAME FROM P";
 $P_part_rows = $pdo->prepare($P_parts);
 $P_part_rows->execute();
 while ($row = $P_part_rows->fetch(PDO::FETCH_ASSOC))
 {
 echo "<option value=" . $row['PNAME'] . ">" . $row['PNAME'] . "</option>";
 }
 echo '</select>';
 echo "</p>";
 // Quantity of parts
 echo "<p>";
 echo '<label for="quan">Enter Quantity of Parts </label>';
 echo '<input type ="text" name="quan">';
 echo "</p>";
 // Selecting supplier
 $S_name = "SELECT SNAME FROM S";
 $S_name_rows = $pdo->prepare($S_name);
 $S_name_rows->execute();
 echo "<p>";
 echo '<label for="name">Choose your supplier: </label>';
 echo '<select name="name" id="name">';
 echo '<option value="select">Supplier</option>';
 while ($row = $S_name_rows->fetch(PDO::FETCH_ASSOC))
 {
 echo "<option value=" . $row['SNAME'] . ">" . $row['SNAME'] . "</option>";
 }
 echo '</select>';
 echo "</p>";
 echo '<input type="submit" value="Buy"/>';
 echo '</p>';
 echo '</form>';
 ?>
 <?php
 $parts_pur = ' ';
 $name = ' ';
 $quan = ' ';
 // no options selected. set as ' ' so it doesnt produce any output ab undefined variables
 if (isset($_POST['parts_pur']) && isset($_POST['name']) && $_POST['quan'] != null)
 {
 // set variables
 $parts_pur = $_POST['parts_pur'];
 $name = $_POST['name'];
 $quan = $_POST['quan'];
 // query statement and prepare
 $update_quan_p = "UPDATE SP SET QTY = QTY - :quan WHERE SP.S IN (SELECT S FROM S WHERE SNAME = :name) AND SP.P IN (SELECT P FROM P
WHERE PNAME = :parts_pur)";
 $update_quan_row_p = $pdo->prepare($update_quan_p);
 $update_quan_row_p->bindParam(':quan', $quan);
 $update_quan_row_p->bindParam(':name', $name);
 $update_quan_row_p->bindParam(':parts_pur', $parts_pur);
 $update_quan_row_p->execute();

 // checking if supplier selected carries that part by
 // counting the rows that were updated with $update_quan_row
 $results = $update_quan_row_p->rowCount();
 if($results > 0)
 {
 echo "You have bought $quan $parts_pur (s) from $name. Their stock has been reduced!";
 }
 else
 {
 echo "$name does not carry this part.";
 }
 }
 else
 {
 echo "Please ensure all fields are filled out";
 }
 ?>
 <!--There must be a form that allows the user to add a new part to the database. No values can be null, so have to update everything-->
 <form method="POST" action="">
 <p>
 <h3>Add a Part to the Inventory</h3>
 <label for="add_p">Part Name</label>
 <input type ="text" name="add_p">'
 </p>
 <p>
 <label for="weight">Weight of Part</label>
 <input type ="text" name="weight">'
 </p>
 <p>
 <label for="color">Color of Part</label>
 <input type ="text" name="color">'
 </p>
 <!--Submit form to see suppliers-->
 <input type="submit" value="Add Part"/>
 </form>
 <?php
 $add_p = ' ';
 $weight = 0;
 $color = ' ';
 if (isset($_POST['add_p']) && $_POST['color'] != null && isset($_POST['weight']))
 {
 $add_p = $_POST['add_p'];
 $weight = $_POST['weight'];
 $color = $_POST['color'];
 // grabbing current primary key from part table (part id, P1, P2... etc)
 $part_id = "SELECT MAX(P) AS cur_id FROM P";
 $id_res = $pdo->query($part_id);
 $parts = $id_res->fetch(PDO::FETCH_ASSOC);
 $cur_id = $parts['cur_id'];

 // incrementing primary key with each new added part
 // using intval function to grab the number part from ID and increment it with each new added part.
 $id_num = intval(substr($cur_id, 1));
 $new_part_id = $id_num + 1;
 // creating full primary key
 $p_primkey = 'P' . $new_part_id;
 $que_p = "INSERT INTO P VALUES (:P, :PNAME, :COLOR, :WEIGHT)";
 $add_part_row = $pdo->prepare($que_p);
 $add_part_row->bindParam(':P', $p_primkey);
 $add_part_row->bindParam(':PNAME', $add_p);
 $add_part_row->bindParam(':COLOR', $color);
 $add_part_row->bindParam(':WEIGHT', $weight);
 $add_part_row->execute();
 echo "<br> You have added part: $add_p to the inventory";
 }
 else
 {
 echo "Please ensure all fields are filled out.";
 }
 ?>
 <!--7 There must be a form that allows a user to choose a supplier and a part, specifying an appropriate quantity, and put the information
into the database
 that indicates that the chosen supplier supplies that many of the chosen part.-->
 <?php
 echo '<form method="POST" action="">';
 echo "<p>";
 echo "<h3>Update the Inventory for a specified Supplier's Part.</h3>";
 echo '<label for="p_update">Choose part to update inventory for: </label>';
 echo '<select name="p_update" id="p_update">';
 echo '<option value="select">Part</option>';
 // Selecting part name
 $P_parts = "SELECT PNAME FROM P";
 $P_part_rows = $pdo->prepare($P_parts);
 $P_part_rows->execute();
 while ($row = $P_part_rows->fetch(PDO::FETCH_ASSOC))
 {
 echo "<option value={$row['PNAME']}>" . $row['PNAME'] . "</option>";
 }
 echo '</select>';
 echo "</p>";
 // Quantity of parts
 echo "<p>";
 echo '<label for="q_update">Enter updated quantity </label>';
 echo '<input type ="text" name="q_update">';
 echo "</p>";
 // Selecting supplier
 $S_name = "SELECT SNAME FROM S";
 $S_name_rows = $pdo->prepare($S_name);
 $S_name_rows->execute();
 echo "<p>";
 echo '<label for="n_update">Supplier to update quantity for: </label>';
 echo '<select name="n_update" id="n_update">';
 echo '<option value="select">Supplier</option>';
 while ($row = $S_name_rows->fetch(PDO::FETCH_ASSOC))
 {
 echo "<option value=" . $row['SNAME'] . ">" . $row['SNAME'] . "</option>";
 }
 echo '</select>';
 echo "</p>";
 echo '<input type="submit" value="Update Quantity"/>';
 echo '</p>';
 echo '</form>';
 ?>
 <?php
 $p_update = ' ';
 $n_update = ' ';
 $q_update = ' ';
 // no options selected. set as ' ' so it doesnt produce any output ab undefined variables
 if (isset($_POST['p_update']) && isset($_POST['n_update']) && $_POST['q_update'] != null)
 {
 // set variables
 $p_update = $_POST['p_update'];
 $n_update = $_POST['n_update'];
 $q_update = $_POST['q_update'];

 // query statement and prepare
 $update_quan = "UPDATE SP SET QTY = :q_update WHERE SP.S IN (SELECT S FROM S WHERE SNAME = :n_update) AND SP.P IN (SELECT P FROM P
WHERE PNAME = :p_update)";
 $update_quan_row = $pdo->prepare($update_quan);
 $update_quan_row->bindParam(':q_update', $q_update);
 $update_quan_row->bindParam(':n_update', $n_update);
 $update_quan_row->bindParam(':p_update', $p_update);
 $update_quan_row->execute();

 $result_update = $update_quan_row->rowCount();
 // checking if supplier selected carries that part by
 // counting the rows that were updated with $update_quan_row
 if($result_update > 0)
 {
 echo "You have updated the quantity of $p_update from $n_update. The new quantity of $p_update for $n_update is: $q_update!";
 }
 else
 {
 // add the part to the table which the supplier doesn't carry
 $que_p_update = "INSERT INTO SP VALUES ((SELECT S FROM S WHERE SNAME = :n_update), (SELECT P FROM P WHERE PNAME = :p_update), :
q_update)";
 $update_part_row = $pdo->prepare($que_p_update);

 $update_part_row->bindParam(':n_update', $n_update);
 $update_part_row->bindParam(':q_update', $q_update);
 $update_part_row->bindParam(':p_update', $p_update);

 $update_part_row->execute();
 echo "You have added a part to this suppliers inventory, and updated the quantity of $p_update from $n_update. The new
quantity of $p_update for $n_update is: $q_update!";
 }
 }
 else
 {
 echo "Please ensure all fields are filled out";
 }
 ?>
 </body>
</html>

 