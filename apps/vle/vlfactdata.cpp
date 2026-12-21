/* vlfactdata.cpp — the vendor's free-function TU for the experiment data.
 *
 * In bin/VLE this TU covers 0x58BE80..0x591E74 and holds
 * init*JieXianZhu, make_fun_graph_bitmap, NK2_Write_hls, NK2_HLS_fun,
 * deal_*_data, free_all_data, loadFactImage, makeFactImage*,
 * makeImageTransparent, judge_name, makeFactImageTurn*,
 * make_fact_two_obj_pic, prepar_fun_graph and new_all_data. The canvas
 * TU calls them through the GOT without seeing their bodies.
 *
 * So far only make_fun_graph_bitmap has moved here. Its body is empty,
 * and when it is visible gcc drops the calls in createQuXian,
 * readDataList and mouseMoveEvent; the vendor keeps all three. The rest
 * of the group still lives in vlecanvasview.cpp. Notes 16 §85.
 */

void make_fun_graph_bitmap(int i)
{
    /* @0x58C01C (8 B): a no-op in the vendor (`jr ra`); the parameter
     * is unused. */
    (void)i;
}
